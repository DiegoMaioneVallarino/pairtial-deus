#include "deusfx/node_registry.hpp"
#include <set>
#include <stdexcept>
namespace deusfx {
namespace {
Error invalid(std::string message) { return {ErrorCode::invalid_argument,std::move(message)}; }
bool valid_kind(ValueKind k) { return k >= ValueKind::null_value && k <= ValueKind::quaternion; }
bool valid_name(std::string_view s) {
    if(s.empty()) return false;
    for(char c:s) if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='.')) return false;
    return true;
}
Uuid fixed(unsigned n) { Uuid u; u.bytes[6]=0x40; u.bytes[8]=0x80; u.bytes[14]=static_cast<std::uint8_t>(n>>8); u.bytes[15]=static_cast<std::uint8_t>(n); return u; }
}
Result<OperatorId> NodeRegistry::add(OperatorDescriptor d) {
    if(d.id.value==Uuid{} || !d.version || !valid_name(d.name) || !valid_name(d.category)) return invalid("invalid operator identity");
    if(d.contract.domain<EvaluationDomain::functional || d.contract.domain>EvaluationDomain::differentiable) return invalid("invalid evaluation domain");
    std::set<std::array<std::uint8_t,16>> ids;
    for(const auto* ports:{&d.inputs,&d.outputs}) {
        std::set<std::string> names;
        for(const auto& p:*ports) if(p.id.value==Uuid{} || !valid_name(p.name) || !valid_kind(p.type) || !ids.insert(p.id.value.bytes).second || !names.insert(p.name).second) return invalid("invalid or duplicate port");
    }
    std::set<std::string> params;
    for(const auto& p:d.parameters) if(!valid_name(p.name)||!valid_kind(p.type)||kind(p.default_value)!=p.type||!params.insert(p.name).second) return invalid("invalid or duplicate parameter");
    for(const auto& [key,e]:entries_) {
        if((e.name==d.name)!=(e.id==d.id)) return invalid("operator identity conflict");
        if(e.id==d.id && e.version==d.version) return invalid("duplicate operator version");
    }
    auto id=d.id; auto key=std::make_pair(d.name,d.version); entries_.emplace(std::move(key),std::move(d)); return id;
}
std::optional<OperatorDescriptor> NodeRegistry::find(std::string_view name,std::uint32_t version) const {
    auto it=entries_.find({std::string(name),version}); if(it==entries_.end()) return {}; return it->second;
}
std::optional<OperatorDescriptor> NodeRegistry::find(OperatorId id,std::uint32_t version) const {
    for(const auto& [key,e]:entries_) { if(e.id==id && e.version==version) return e; } return {};
}
std::vector<OperatorDescriptor> NodeRegistry::list() const { std::vector<OperatorDescriptor> out; for(const auto& [key,e]:entries_) out.push_back(e); return out; }
NodeRegistry builtin_node_registry() {
    NodeRegistry r;
    auto port=[](unsigned id,std::string name){return PortDefinition{{fixed(id)},std::move(name),ValueKind::real};};
    auto add=[&](OperatorDescriptor d){ if(std::holds_alternative<Error>(r.add(std::move(d)))) throw std::logic_error("invalid builtin descriptor"); };
    OperatorContract c{EvaluationDomain::functional,true,true,true,false,0};
    add({{fixed(1)},1,"core.constant","core",{}, {port(101,"value")},{{"value",ValueKind::real,0.0}},c});
    add({{fixed(2)},1,"math.add","math",{port(201,"a"),port(202,"b")},{port(203,"result")},{},c});
    add({{fixed(3)},1,"math.multiply","math",{port(301,"a"),port(302,"b")},{port(303,"result")},{},c});
    add({{fixed(4)},1,"core.output","core",{port(401,"value")},{port(402,"result")},{},c});
    return r;
}
}
