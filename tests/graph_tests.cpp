#include <deusfx/graph.hpp>
using namespace deusfx;
template<class T> bool fail(const Result<T>& r){return std::holds_alternative<Error>(r);}
int main(int argc,char** argv){if(argc!=2)return 1;std::string_view t=argv[1];auto r=builtin_node_registry();auto c=*r.find("core.constant",1),a=*r.find("math.add",1);Graph g(r);auto x=std::get<NodeId>(g.add_node(c.name)),y=std::get<NodeId>(g.add_node(a.name)),z=std::get<NodeId>(g.add_node(a.name));Edge xy{x,c.outputs[0].id,y,a.inputs[0].id},yz{y,a.outputs[0].id,z,a.inputs[0].id};
if(t=="instances")return x==y||g.nodes().size()!=3||!fail(g.add_node(c.name,99))||std::get<double>(g.nodes()[0].parameters.at("value"))!=0;
if(t=="connections"){if(fail(g.connect(xy))||!fail(g.connect(xy))||!fail(g.connect({x,a.outputs[0].id,z,a.inputs[0].id})))return 2;auto d=c;d.id=OperatorId::random();d.name="test.string";d.outputs[0].type=ValueKind::string;r.add(d);Graph h(r);auto s=std::get<NodeId>(h.add_node(d.name)),n=std::get<NodeId>(h.add_node(a.name));return !fail(h.connect({s,d.outputs[0].id,n,a.inputs[0].id}));}
if(t=="cycles"){if(fail(g.connect(xy))||fail(g.connect(yz)))return 3;return !fail(g.connect({z,a.outputs[0].id,y,a.inputs[1].id}))||!fail(g.connect({z,a.outputs[0].id,z,a.inputs[1].id}))||g.edges().size()!=2;}
if(t=="dependencies"){g.connect(xy);g.connect(yz);return std::get<std::vector<NodeId>>(g.topological_order())!=std::vector<NodeId>{x,y,z}||std::get<std::vector<NodeId>>(g.downstream(x))!=std::vector<NodeId>{y,z};}
if(t=="history"){g.connect(xy);if(fail(g.remove_node(x))||!g.edges().empty()||fail(g.undo())||g.edges().size()!=1||fail(g.redo())||!g.edges().empty())return 4;g.undo();g.disconnect(xy);return !fail(g.redo());}
if(t=="parameters"){if(fail(g.set_parameter(x,"value",5.0))||!fail(g.set_parameter(x,"value",true))||!fail(g.set_parameter(x,"missing",1.0)))return 5;g.undo();return std::get<double>(g.nodes()[0].parameters.at("value"))!=0;}
return 9;}
