#include "deusfx/evaluator.hpp"
#include <algorithm>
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
Result<EvaluationResult> evaluate(const Graph& graph, NodeId target, PortId output, const ExecutionRegistry& registry) {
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
            auto function=*f; auto result=function({id,inputs,n.parameters});
            if(auto e=std::get_if<Error>(&result)) return error(e->message);
            auto values=std::get<NamedValues>(std::move(result));
            if(values.size()!=d.outputs.size()) return error("output count mismatch");
            for(const auto& out:d.outputs){auto it=values.find(out.name);if(it==values.end()||kind(it->second)!=out.type)return error("invalid output "+out.name);}
            results.emplace(id,std::move(values));
        } catch(const std::exception& e){return error(e.what());} catch(...){return error("unknown operator exception");}
    }
    return EvaluationResult{results.at(target).at(p->name),results.size()};
}
}
