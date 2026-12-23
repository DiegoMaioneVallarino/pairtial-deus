#include <deusfx/serialization.hpp>
#include <bit>
#include <limits>
#include <iostream>
using namespace deusfx;
using namespace deusfx::serialization;
#define CHECK(x) if(!(x)){std::cerr<<"failed line "<<__LINE__<<'\n';return 1;}
int main(int argc,char** argv){if(argc!=2)return 2;std::string c=argv[1];
if(c=="values") {for(const Value& v:std::vector<Value>{Value{},true,false,std::int64_t(-9223372036854775807LL-1),-0.0,std::string("a\0b",3),Vec2{1,2},Vec3{1,2,3},Vec4{1,2,3,4},Mat4{},Quaternion{1,2,3,4},std::numeric_limits<double>::infinity(),std::bit_cast<double>(0x7ff8000000001234ULL)}){auto s=encode(v);auto r=decode(s);CHECK(std::holds_alternative<Value>(r));CHECK(encode(std::get<Value>(r))==s);}}
else if(c=="uuid"){auto id=Uuid::random();auto r=decode_uuid(encode_uuid(id));CHECK(std::get<Uuid>(r)==id);CHECK(std::holds_alternative<Error>(decode_uuid("DFX2:u")));}
else if(c=="malformed"){for(auto s:{"","DFX2:0","DFX1:0x","DFX1:11x","DFX1:2","DFX1:4f","DFX1:4zz","DFX1:a","DFX1:3000000000000000g"}){CHECK(std::holds_alternative<Error>(decode(s)));}}
else if(c=="buffer"){TypedBuffer<double> b(3);b.set(1,-0.0);b.set(2,3.5);auto s=encode_buffer(b);auto r=decode_buffer(s);CHECK(std::holds_alternative<TypedBuffer<double>>(r));CHECK(encode_buffer(std::get<TypedBuffer<double>>(r))==s);CHECK(std::holds_alternative<Error>(decode_buffer(s,std::make_shared<MemoryBudget>(8))));CHECK(std::holds_alternative<Error>(decode_buffer("DFX1:b1")));}
else if(c=="files"){auto dir=std::filesystem::temp_directory_path()/Uuid::random().str();std::filesystem::create_directory(dir);struct Cleanup{std::filesystem::path p;~Cleanup(){std::error_code e;std::filesystem::remove_all(p,e);}} cleanup{dir};auto p=dir/"record";CHECK(std::holds_alternative<int>(save_atomic(p,"first")));CHECK(std::holds_alternative<int>(save_atomic(p,"second")));CHECK(std::get<std::string>(load(p))=="second");CHECK(std::holds_alternative<Error>(save_atomic(dir,"bad")));CHECK(std::get<std::string>(load(p))=="second");CHECK(std::holds_alternative<Error>(load(dir/"missing")));}
else return 2;return 0;}
