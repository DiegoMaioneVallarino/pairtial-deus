#include "deusfx/evaluator.hpp"
#include <algorithm>
#include "deusfx/serialization.hpp"
#include <exception>
#include <unordered_set>
namespace deusfx {
namespace { Error invalid(std::string s) { return {ErrorCode::invalid_argument,std::move(s)}; } }
const OperatorFunction* ExecutionRegistry::find(OperatorId id, std::uint32_t version) const {
    for (const auto& e: entries_) if(e.id==id && e.version==version) return &e.function;
    return nullptr;
}
Result<bool> ExecutionRegistry::add(OperatorId id, std::uint32_t version, OperatorFunction f) {
    if(id.value==Uuid{} || !version || !f || find(id,version)) return invalid("invalid or duplicate execution registration");
    entries_.push_back({id,version,std::move(f)}); return true;
}
ExecutionRegistry builtin_execution_registry() {
    ExecutionRegistry r; auto descriptors=builtin_node_registry();
    auto add=[&](const char* name, OperatorFunction f){ auto d=descriptors.find(name,1); r.add(d->id,d->version,std::move(f)); };
    add("core.constant",[](const EvaluationContext& c)->Result<NamedValues>{return NamedValues{{"value",c.parameters.at("value")}};});
    add("math.add",[](const EvaluationContext& c)->Result<NamedValues>{return NamedValues{{"result",std::get<double>(c.inputs.at("a"))+std::get<double>(c.inputs.at("b"))}};});
    add("math.multiply",[](const EvaluationContext& c)->Result<NamedValues>{return NamedValues{{"result",std::get<double>(c.inputs.at("a"))*std::get<double>(c.inputs.at("b"))}};});
    add("core.output",[](const EvaluationContext& c)->Result<NamedValues>{return NamedValues{{"result",c.inputs.at("value")}};});
    return r;
}
namespace {
void field(std::string& key, std::string_view value) { key+=std::to_string(value.size()); key+=':'; key+=value; }
void fields(std::string& key,const NamedValues& values) { field(key,std::to_string(values.size())); for(const auto& [name,value]:values){field(key,name);field(key,serialization::encode(value));} }
}
std::optional<NamedValues> EvaluationCache::lookup(const std::string& key) {
    for(auto it=entries_.begin();it!=entries_.end();++it) if(it->key==key){auto result=it->values;entries_.splice(entries_.begin(),entries_,it);return result;}
    return {};
}
void EvaluationCache::store(std::string key, NamedValues values) {
    std::string encoded; fields(encoded,values);
    if(key.size()>limit_ || encoded.size()>limit_-key.size()) return;
    const auto bytes=key.size()+encoded.size();
    for(auto it=entries_.begin();it!=entries_.end();++it) if(it->key==key){used_-=it->bytes;entries_.erase(it);break;}
    while(used_>limit_-bytes){used_-=entries_.back().bytes;entries_.pop_back();}
    entries_.push_front({std::move(key),std::move(values),bytes});used_+=bytes;
}
static Result<EvaluationResult> run_impl(const Graph& graph, NodeId target, PortId output, const ExecutionRegistry& registry, EvaluationCache* cache, std::stop_token stop) {
    std::size_t executed=0,hits=0;
    if(stop.stop_requested()) return invalid("evaluation cancelled");
    // Snapshot isolates evaluation from edits made through external callback captures.
    const auto nodes=graph.nodes(); const auto edges=graph.edges();
    auto order=graph.topological_order(); if(auto e=std::get_if<Error>(&order)) return *e;
    std::unordered_map<NodeId,const NodeInstance*,IdHash<struct NodeTag>> index;
    for(const auto& n:nodes) index.emplace(n.id,&n);
    auto t=index.find(target); if(t==index.end()) return invalid("unknown target node");
    const auto& ports=t->second->descriptor.outputs;
    auto p=std::find_if(ports.begin(),ports.end(),[&](const auto& x){return x.id==output;});
    if(p==ports.end()) return invalid("unknown target output");
    std::unordered_map<NodeId,std::vector<const Edge*>,IdHash<struct NodeTag>> incoming;
    for(const auto& e:edges) incoming[e.target].push_back(&e);
    std::unordered_set<NodeId,IdHash<struct NodeTag>> needed{target}; std::vector<NodeId> pending{target};
    while(!pending.empty()){auto id=pending.back();pending.pop_back();for(auto e:incoming[id]) if(needed.insert(e->source).second) pending.push_back(e->source);}
    std::unordered_map<NodeId,NamedValues,IdHash<struct NodeTag>> results;
    for(auto id:std::get<std::vector<NodeId>>(order)) {
        if(!needed.contains(id)) continue;
        if(stop.stop_requested()) return invalid("evaluation cancelled");
        const auto& n=*index.at(id); const auto& d=n.descriptor;
        auto error=[&](std::string s){return invalid(id.value.str()+" "+d.name+": "+s);};
        if(d.contract.domain!=EvaluationDomain::functional || !d.contract.pure || !d.contract.deterministic) return error("unsupported execution contract");
        auto f=registry.find(d.id,d.version); if(!f) return error("missing implementation");
        NamedValues inputs;
        for(const auto& port:d.inputs){
            const auto& links=incoming[id]; auto link=std::find_if(links.begin(),links.end(),[&](auto e){return e->input==port.id;});
            if(link==links.end()) return error("missing input "+port.name);
            const auto& source=index.at((*link)->source)->descriptor.outputs;
            auto sp=std::find_if(source.begin(),source.end(),[&](const auto& x){return x.id==(*link)->output;});
            if(sp==source.end()) return error("unknown source port");
            const auto& v=results.at((*link)->source).at(sp->name);
            if(kind(v)!=port.type) return error("input type mismatch");
            inputs.emplace(port.name,v);
        }
        try {
            std::string key;
            if(cache){
                field(key,id.value.str());field(key,d.id.value.str());field(key,std::to_string(d.version));
                fields(key,inputs);fields(key,n.parameters);
                for(const auto& out:d.outputs){field(key,out.name);field(key,out.id.value.str());field(key,std::to_string(static_cast<int>(out.type)));}
                if(auto hit=cache->lookup(key)){results.emplace(id,std::move(*hit));++hits;continue;}
            }
            auto function=*f; auto result=function({id,inputs,n.parameters});
            if(stop.stop_requested()) return invalid("evaluation cancelled");
            if(auto e=std::get_if<Error>(&result)) return error(e->message);
            auto values=std::get<NamedValues>(std::move(result));
            if(values.size()!=d.outputs.size()) return error("output count mismatch");
            for(const auto& out:d.outputs){auto it=values.find(out.name);if(it==values.end()||kind(it->second)!=out.type)return error("invalid output "+out.name);}
            if(cache) cache->store(std::move(key),values);
            results.emplace(id,std::move(values));++executed;
        } catch(const std::exception& e){return error(e.what());} catch(...){return error("unknown operator exception");}
    }
    return EvaluationResult{results.at(target).at(p->name),executed,hits};
}
Result<EvaluationResult> evaluate(const Graph& graph, NodeId target, PortId output,const ExecutionRegistry& registry){return run_impl(graph,target,output,registry,nullptr,{});}
Result<EvaluationResult> EvaluationSession::run(const Graph& graph,NodeId target,PortId output,std::stop_token stop){return run_impl(graph,target,output,registry_,&cache_,stop);}
}
