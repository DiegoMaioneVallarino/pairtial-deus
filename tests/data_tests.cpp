#include "deusfx/data.hpp"
#include <type_traits>
#include <iostream>
using namespace deusfx;
static_assert(!std::is_convertible_v<NodeId,PortId>);
#define CHECK(x) do { if(!(x)) { std::cerr << #x << '\n'; return 1; } } while(false)
int main(int argc,char** argv) {
 if(argc!=2) return 2; std::string_view c=argv[1];
 if(c=="uuid") { auto id=Uuid::random(); CHECK(Uuid::parse(id.str())==id); CHECK((id.bytes[6]>>4)==4); CHECK((id.bytes[8]>>6)==2); CHECK(!Uuid::parse("bad")); CHECK(!Uuid::parse("00000000-0000-0000-0000-00000000000z")); CHECK(Uuid::parse("ABCDEF00-0000-0000-0000-000000000000")->str()=="abcdef00-0000-0000-0000-000000000000"); }
 else if(c=="ids") { auto id=NodeId::random(); auto copy=id; CHECK(id==copy); std::unordered_map<NodeId,int,IdHash<NodeTag>> m; m[id]=7; CHECK(m.at(copy)==7); }
 else if(c=="values") { std::array<Value,10> v{Value{},true,std::int64_t{42},2.5,std::string("hello"),Vec2{},Vec3{},Vec4{},Mat4{},Quaternion{}}; for(std::size_t i=0;i<v.size();++i) CHECK(static_cast<std::size_t>(kind(v[i]))==i); CHECK(std::get<Mat4>(v[8]).elements[15]==1); CHECK(std::get<Quaternion>(v[9]).w==1); }
 else if(c=="registry") { TypeRegistry r; auto id=TypeId::random(); CHECK(std::holds_alternative<TypeId>(r.add({id,"real",ValueKind::real}))); CHECK(r.find("real")->id==id); CHECK(r.find(id)->storage==ValueKind::real); CHECK(!r.find("missing")); CHECK(std::holds_alternative<Error>(r.add({id,"other",ValueKind::real}))); CHECK(std::holds_alternative<Error>(r.add({TypeId::random(),"real",ValueKind::real}))); CHECK(std::holds_alternative<Error>(r.add({{},"nil",ValueKind::real}))); }
 else return 2; return 0;
}
