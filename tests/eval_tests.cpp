#include <deusfx/evaluator.hpp>
#include <iostream>
#include <stdexcept>
using namespace deusfx;
template<class T> T get(Result<T> r){if(auto e=std::get_if<Error>(&r))throw std::runtime_error(e->message);return std::get<T>(std::move(r));}
int main(int argc,char** argv){try{if(argc!=2)return 1;std::string_view test=argv[1];auto r=builtin_node_registry();auto c=*r.find("core.constant",1),a=*r.find("math.add",1),m=*r.find("math.multiply",1),o=*r.find("core.output",1);Graph g(r);auto x=get(g.add_node(c.name)),y=get(g.add_node(c.name)),z=get(g.add_node(c.name)),sum=get(g.add_node(a.name)),mul=get(g.add_node(m.name)),out=get(g.add_node(o.name));get(g.set_parameter(x,"value",5.0));get(g.set_parameter(y,"value",3.0));get(g.set_parameter(z,"value",2.0));get(g.connect({x,c.outputs[0].id,sum,a.inputs[0].id}));
if(test=="missing")return !std::holds_alternative<Error>(evaluate(g,sum,a.outputs[0].id));
get(g.connect({y,c.outputs[0].id,sum,a.inputs[1].id}));get(g.connect({sum,a.outputs[0].id,mul,m.inputs[0].id}));get(g.connect({z,c.outputs[0].id,mul,m.inputs[1].id}));get(g.connect({mul,m.outputs[0].id,out,o.inputs[0].id}));
if(test=="pipeline"){auto v=get(evaluate(g,out,o.outputs[0].id));std::cout<<"(5 + 3) * 2 = "<<std::get<double>(v.value)<<"; nodes="<<v.evaluated_nodes<<'\n';if(std::get<double>(v.value)!=16||v.evaluated_nodes!=6)return 2;get(g.set_parameter(x,"value",7.0));return std::get<double>(get(evaluate(g,out,o.outputs[0].id)).value)!=20;}
if(test=="demand"){get(g.add_node(a.name));auto v=get(evaluate(g,sum,a.outputs[0].id));return v.evaluated_nodes!=3||std::get<double>(v.value)!=8;}
if(test=="cache"){EvaluationSession session;auto first=get(session.run(g,out,o.outputs[0].id));auto warm=get(session.run(g,out,o.outputs[0].id));get(g.set_parameter(x,"value",7.0));auto edit=get(session.run(g,out,o.outputs[0].id));std::cout<<first.evaluated_nodes<<" cold; "<<warm.cache_hits<<" warm hits; "<<edit.evaluated_nodes<<" recooked; "<<edit.cache_hits<<" hits\n";return first.evaluated_nodes!=6||warm.evaluated_nodes!=0||warm.cache_hits!=6||edit.evaluated_nodes!=4||edit.cache_hits!=2||std::get<double>(edit.value)!=20;}
if(test=="budget"){EvaluationSession session(0);get(session.run(g,out,o.outputs[0].id));return session.cache_bytes()!=0||get(session.run(g,out,o.outputs[0].id)).evaluated_nodes!=6;}
if(test=="eviction"){EvaluationCache cache(75);cache.store("a",{{"v",1.0}});cache.store("b",{{"v",2.0}});if(!cache.lookup("a"))return 1;cache.store("c",{{"v",3.0}});return cache.lookup("b").has_value()||!cache.lookup("a")||!cache.lookup("c")||cache.bytes()>75;}
if(test=="cancel"){EvaluationSession session;std::stop_source stop;stop.request_stop();return !std::holds_alternative<Error>(session.run(g,out,o.outputs[0].id,stop.get_token()))||session.cache_bytes()!=0;}
if(test=="undo_cache"){EvaluationSession session;get(session.run(g,out,o.outputs[0].id));get(g.set_parameter(x,"value",7.0));get(session.run(g,out,o.outputs[0].id));get(g.undo());auto v=get(session.run(g,out,o.outputs[0].id));return v.cache_hits!=6||std::get<double>(v.value)!=16;}
ExecutionRegistry e;
if(test=="registry"){auto f=[](const EvaluationContext&)->Result<NamedValues>{return NamedValues{{"value",1.0}};};get(e.add(c.id,1,f));return !std::holds_alternative<Error>(e.add(c.id,1,f))||!std::holds_alternative<Error>(evaluate(g,sum,a.outputs[0].id,e))||!std::holds_alternative<Error>(evaluate(g,x,PortId::random()));}
if(test=="outputs"){get(e.add(c.id,1,[](const EvaluationContext&)->Result<NamedValues>{return NamedValues{{"value",true}};}));return !std::holds_alternative<Error>(evaluate(g,x,c.outputs[0].id,e));}
if(test=="exceptions"){get(e.add(c.id,1,[](const EvaluationContext&)->Result<NamedValues>{throw std::runtime_error("test exception");}));auto v=evaluate(g,x,c.outputs[0].id,e);return !std::holds_alternative<Error>(v)||std::get<Error>(v).message.find("test exception")==std::string::npos;}
return 9;}catch(const std::exception& e){std::cerr<<e.what();return 10;}}
