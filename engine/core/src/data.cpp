#include "deusfx/data.hpp"
#include <random>
namespace deusfx {
Uuid Uuid::random() {
    std::random_device rng; std::uniform_int_distribution<unsigned> dist(0,255);
    Uuid id; for(auto& b:id.bytes) b=static_cast<std::uint8_t>(dist(rng));
    id.bytes[6]=(id.bytes[6]&15)|64; id.bytes[8]=(id.bytes[8]&63)|128; return id;
}
std::string Uuid::str() const {
    constexpr char hex[]="0123456789abcdef"; std::string out;
    for(std::size_t i=0;i<bytes.size();++i) { if(i==4||i==6||i==8||i==10) out+='-'; out+=hex[bytes[i]>>4]; out+=hex[bytes[i]&15]; } return out;
}
std::optional<Uuid> Uuid::parse(std::string_view s) {
    if(s.size()!=36) return {};
    auto digit=[](char c)->int { if(c>='0'&&c<='9') return c-'0'; if(c>='a'&&c<='f') return c-'a'+10; if(c>='A'&&c<='F') return c-'A'+10; return -1; };
    Uuid id; std::size_t p=0;
    for(std::size_t i=0;i<16;++i) { if(i==4||i==6||i==8||i==10) { if(s[p++]!='-') return {}; } int a=digit(s[p++]),b=digit(s[p++]); if(a<0||b<0) return {}; id.bytes[i]=static_cast<std::uint8_t>(a*16+b); } return id;
}
std::size_t UuidHash::operator()(const Uuid& id) const noexcept { std::size_t h=0; for(auto b:id.bytes) h=h*131+b; return h; }
ValueKind kind(const Value& v) { if(v.valueless_by_exception()) throw std::bad_variant_access{}; return static_cast<ValueKind>(v.index()); }
Result<TypeId> TypeRegistry::add(TypeDescriptor d) {
    if(d.name.empty()||d.id.value==Uuid{}||static_cast<unsigned>(d.storage)>static_cast<unsigned>(ValueKind::quaternion)||find(d.id)||entries_.contains(d.name)) return Error{ErrorCode::invalid_argument,"Invalid or duplicate type"};
    auto id=d.id; auto name=d.name; entries_.emplace(std::move(name),std::move(d)); return id;
}
std::optional<TypeDescriptor> TypeRegistry::find(std::string_view name) const { auto i=entries_.find(std::string(name)); if(i==entries_.end()) return {}; return i->second; }
std::optional<TypeDescriptor> TypeRegistry::find(TypeId id) const { for(const auto& [name,d]:entries_) if(d.id==id) return d; return {}; }
}
