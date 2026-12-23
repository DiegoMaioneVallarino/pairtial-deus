#include "deusfx/graph.hpp"
#include <algorithm>
#include <deque>
namespace deusfx {
namespace {
Error invalid(std::string message){return {ErrorCode::invalid_argument,std::move(message)};}
auto locate(const std::vector<NodeInstance>& nodes,NodeId id){return std::find_if(nodes.begin(),nodes.end(),[&](const auto& n){return n.id==id;});}
Result<std::vector<NodeId>> order(const std::vector<NodeInstance>& nodes,const std::vector<Edge>& edges){
    std::unordered_map<NodeId,std::size_t,IdHash<struct NodeTag>> index;
    for(std::size_t i=0;i<nodes.size();++i) index.emplace(nodes[i].id,i);
    std::vector<std::size_t> degree(nodes.size()); std::vector<std::vector<std::size_t>> adj(nodes.size());
    for(const auto& e:edges){auto a=index.find(e.source),b=index.find(e.target); if(a==index.end()||b==index.end()) return invalid("missing endpoint"); adj[a->second].push_back(b->second); ++degree[b->second];}
    std::deque<std::size_t> ready; for(std::size_t i=0;i<nodes.size();++i) if(!degree[i]) ready.push_back(i);
    std::vector<NodeId> result; while(!ready.empty()){auto i=ready.front();ready.pop_front();result.push_back(nodes[i].id);for(auto j:adj[i]) if(--degree[j]==0) ready.push_back(j);}
    if(result.size()!=nodes.size()) return invalid("cycle detected");
    return result;
}
}
void Graph::publish(State next){if(limit_){undo_.push_back(state_);if(undo_.size()>limit_)undo_.erase(undo_.begin());}state_=std::move(next);redo_.clear();}
Result<NodeId> Graph::add_node(std::string_view name,std::uint32_t version){NodeId id;do{id=NodeId::random();}while(id.value==Uuid{}||locate(state_.nodes,id)!=state_.nodes.end());return restore_node(id,name,version);}
Result<NodeId> Graph::restore_node(NodeId id,std::string_view name,std::uint32_t version){auto d=registry_.find(name,version);if(!d)return invalid("unknown operator version");if(id.value==Uuid{}||locate(state_.nodes,id)!=state_.nodes.end())return invalid("invalid or duplicate node identity");NodeInstance n{id,*d,{}};for(const auto& p:d->parameters)n.parameters.emplace(p.name,p.default_value);auto next=state_;next.nodes.push_back(std::move(n));publish(std::move(next));return id;}
Result<bool> Graph::remove_node(NodeId id){if(locate(state_.nodes,id)==state_.nodes.end())return invalid("unknown node");auto next=state_;std::erase_if(next.nodes,[&](const auto& n){return n.id==id;});std::erase_if(next.edges,[&](const auto& e){return e.source==id||e.target==id;});publish(std::move(next));return true;}
Result<bool> Graph::connect(Edge e){auto a=locate(state_.nodes,e.source),b=locate(state_.nodes,e.target);if(a==state_.nodes.end()||b==state_.nodes.end())return invalid("unknown endpoint");auto out=std::find_if(a->descriptor.outputs.begin(),a->descriptor.outputs.end(),[&](const auto& p){return p.id==e.output;});auto in=std::find_if(b->descriptor.inputs.begin(),b->descriptor.inputs.end(),[&](const auto& p){return p.id==e.input;});if(out==a->descriptor.outputs.end()||in==b->descriptor.inputs.end()||out->type!=in->type)return invalid("invalid or incompatible ports");for(const auto& old:state_.edges)if(old.target==e.target&&old.input==e.input)return invalid("input already connected");auto next=state_;next.edges.push_back(e);if(std::holds_alternative<Error>(order(next.nodes,next.edges)))return invalid("cycle detected");publish(std::move(next));return true;}
Result<bool> Graph::disconnect(Edge e){auto next=state_;if(!std::erase(next.edges,e))return invalid("unknown edge");publish(std::move(next));return true;}
Result<bool> Graph::set_parameter(NodeId id,std::string_view name,Value value){auto n=locate(state_.nodes,id);if(n==state_.nodes.end())return invalid("unknown node");auto p=n->parameters.find(std::string(name));if(p==n->parameters.end()||kind(p->second)!=kind(value))return invalid("invalid parameter");auto next=state_;next.nodes[static_cast<std::size_t>(n-state_.nodes.begin())].parameters.at(std::string(name))=std::move(value);publish(std::move(next));return true;}
Result<bool> Graph::undo(){if(undo_.empty())return invalid("nothing to undo");redo_.push_back(state_);state_=std::move(undo_.back());undo_.pop_back();return true;}
Result<bool> Graph::redo(){if(redo_.empty())return invalid("nothing to redo");undo_.push_back(state_);state_=std::move(redo_.back());redo_.pop_back();return true;}
Result<std::vector<NodeId>> Graph::topological_order()const{return order(state_.nodes,state_.edges);}
Result<std::vector<NodeId>> Graph::downstream(NodeId id)const{if(locate(state_.nodes,id)==state_.nodes.end())return invalid("unknown node");std::unordered_map<NodeId,std::vector<NodeId>,IdHash<struct NodeTag>> adj;for(const auto& e:state_.edges)adj[e.source].push_back(e.target);std::unordered_map<NodeId,bool,IdHash<struct NodeTag>> seen;seen[id]=true;std::vector<NodeId> queue{id};for(std::size_t i=0;i<queue.size();++i)for(auto n:adj[queue[i]])if(seen.emplace(n,true).second)queue.push_back(n);queue.erase(queue.begin());return queue;}
}
