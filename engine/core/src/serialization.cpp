#include <deusfx/serialization.hpp>
#include <bit>
#include <fstream>
#include <limits>
#include <charconv>
#include <system_error>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
namespace deusfx::serialization {
namespace {
static_assert(sizeof(double)==8 && std::numeric_limits<double>::is_iec559);
constexpr std::string_view prefix="DFX1:";
Error bad() { return {ErrorCode::invalid_argument,"invalid or oversized DFX1 record"}; }
Error io() { return {ErrorCode::internal_error,"file operation failed"}; }
constexpr char digits[]="0123456789abcdef";
void hex(std::string& s, std::uint64_t n, unsigned width) { for(unsigned i=width;i>0;--i) s+=digits[(n>>((i-1)*4))&15]; }
std::uint64_t readhex(std::string_view s) { std::uint64_t n=0; if(s.empty()||s.size()>16) throw std::invalid_argument("hex"); for(char c:s){ auto p=std::string_view(digits).find(c); if(p==std::string_view::npos) throw std::invalid_argument("hex"); n=(n<<4)|p; } return n; }
void real(std::string& s,double d){hex(s,std::bit_cast<std::uint64_t>(d),16);}
double number(std::string_view s){return std::bit_cast<double>(readhex(s));}
std::string_view body(std::string_view s){if(s.size()>max_bytes||!s.starts_with(prefix)) throw std::invalid_argument("header"); return s.substr(prefix.size());}
}
std::string encode(const Value& v){
 std::string s(prefix); s+=digits[v.index()];
 std::visit([&](const auto& x){using T=std::decay_t<decltype(x)>;
 if constexpr(std::is_same_v<T,bool>) s+=x?'1':'0';
 else if constexpr(std::is_same_v<T,std::int64_t>) hex(s,std::bit_cast<std::uint64_t>(x),16);
 else if constexpr(std::is_same_v<T,double>) real(s,x);
 else if constexpr(std::is_same_v<T,std::string>){if(x.size()>(max_bytes-6)/2) throw std::length_error("record too large"); for(unsigned char c:x) hex(s,c,2);}
 else if constexpr(std::is_same_v<T,Mat4>) {for(double d:x.elements) real(s,d);}
 else if constexpr(!std::is_same_v<T,std::monostate>){real(s,x.x);real(s,x.y);if constexpr(!std::is_same_v<T,Vec2>) real(s,x.z);if constexpr(std::is_same_v<T,Vec4>||std::is_same_v<T,Quaternion>) real(s,x.w);}
 },v); return s;
}
Result<Value> decode(std::string_view text){try{auto s=body(text);if(s.empty()) return bad();char tag=s.front();s.remove_prefix(1);auto d=[&](std::size_t i){return number(s.substr(i*16,16));};switch(tag){
 case '0': if(s.empty()) return Value{};break;
 case '1': if(s=="0"||s=="1") return Value{s=="1"};break;
 case '2': if(s.size()==16) return Value{std::bit_cast<std::int64_t>(readhex(s))};break;
 case '3': if(s.size()==16) return Value{d(0)};break;
 case '4': if(s.size()%2==0){std::string x; x.reserve(s.size()/2);for(std::size_t i=0;i<s.size();i+=2)x+=static_cast<char>(readhex(s.substr(i,2)));return Value{std::move(x)};}break;
 case '5': if(s.size()==32) return Value{Vec2{d(0),d(1)}};break;
 case '6': if(s.size()==48) return Value{Vec3{d(0),d(1),d(2)}};break;
 case '7': if(s.size()==64) return Value{Vec4{d(0),d(1),d(2),d(3)}};break;
 case '8': if(s.size()==256){Mat4 m;for(std::size_t i=0;i<16;++i)m.elements[i]=d(i);return Value{m};}break;
 case '9': if(s.size()==64) return Value{Quaternion{d(0),d(1),d(2),d(3)}};break;
 } }catch(const std::exception&){return bad();}return bad();}
std::string encode_uuid(const Uuid& id){return std::string(prefix)+"u"+id.str();}
Result<Uuid> decode_uuid(std::string_view text){try{auto s=body(text);if(s.size()==37&&s.front()=='u'){auto id=Uuid::parse(s.substr(1));if(id&&encode_uuid(*id)==text)return *id;}}catch(const std::exception&){}return bad();}
std::string encode_buffer(const TypedBuffer<double>& b){if(b.size()>(max_bytes-6)/16)throw std::length_error("record too large");std::string s="DFX1:b";s.reserve(6+b.size()*16);for(std::size_t i=0;i<b.size();++i)real(s,b.at(i));return s;}
Result<TypedBuffer<double>> decode_buffer(std::string_view text,std::shared_ptr<MemoryBudget> budget){try{auto s=body(text);if(s.empty()||s.front()!='b'||(s.size()-1)%16) return bad();s.remove_prefix(1);TypedBuffer<double> b(s.size()/16,std::move(budget));for(std::size_t i=0;i<b.size();++i)b.set(i,number(s.substr(i*16,16)));return b;}catch(const std::exception&){return bad();}}
Result<int> save_atomic(const std::filesystem::path& path,std::string_view bytes){if(bytes.size()>max_bytes)return bad();std::filesystem::path dir;bool owned=false;try{dir=path.parent_path()/ (".dfx-"+Uuid::random().str());if(!std::filesystem::create_directory(dir))return io();owned=true;auto tmp=dir/"record";{std::ofstream f(tmp,std::ios::binary);f.write(bytes.data(),static_cast<std::streamsize>(bytes.size()));f.close();if(!f)throw std::runtime_error("write");}
#ifdef _WIN32
 if(!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING))throw std::runtime_error("replace");
#else
 std::filesystem::rename(tmp,path);
#endif
 std::error_code ec;std::filesystem::remove(dir,ec);return 0;}catch(const std::exception&){std::error_code ec;if(owned)std::filesystem::remove_all(dir,ec);return io();}}
Result<std::string> load(const std::filesystem::path& path){std::ifstream f(path,std::ios::binary);if(!f)return io();std::string s;char chunk[4096];while(f){f.read(chunk,sizeof chunk);auto n=static_cast<std::size_t>(f.gcount());if(n>max_bytes-s.size())return bad();s.append(chunk,n);}if(!f.eof()||f.bad())return io();return s;}
}
