#include <deusfx/node_registry.hpp>
#include <string_view>
using namespace deusfx;
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    std::string_view test=argv[1]; auto r=builtin_node_registry(); auto d=*r.find("math.add",1);
    auto rejected=[&](OperatorDescriptor x){return std::holds_alternative<Error>(r.add(std::move(x)));};
    if(test=="builtins") { auto r2=builtin_node_registry(); return r.list().size()!=4 || r2.find(d.id,1)->inputs[0].id!=d.inputs[0].id || r.find("missing",1).has_value(); }
    if(test=="versions") { if(!rejected(d)) return 2; d.version=2; if(rejected(d)||!r.find(d.id,2)||!r.find(d.id,1)) return 3; d.name="math.other"; return !rejected(d); }
    d.version=2;
    if(test=="ports") { auto x=d; x.outputs[0].id=x.inputs[0].id; if(!rejected(x)) return 4; x=d; x.inputs[1].name=x.inputs[0].name; if(!rejected(x)) return 5; x=d; x.inputs[0].id={}; return !rejected(x)||r.list().size()!=4; }
    if(test=="parameters") { d.parameters={{"x",ValueKind::real,true}}; if(!rejected(d)) return 6; d.parameters={{"x",ValueKind::real,1.0},{"x",ValueKind::real,2.0}}; return !rejected(d); }
    if(test=="contracts") { if(!d.contract.pure||!d.contract.deterministic||!d.contract.thread_safe) return 7; d.contract.domain=static_cast<EvaluationDomain>(99); if(!rejected(d)) return 8; d.contract.domain=EvaluationDomain::stateful; d.contract.pure=false; return rejected(d); }
    return 9;
}
