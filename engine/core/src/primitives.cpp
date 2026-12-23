#include "deusfx/primitives.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>
namespace deusfx {
namespace {
Error invalid() { return {ErrorCode::invalid_argument,"invalid primitive dimensions or resolution"}; }
bool positive(double x) { return std::isfinite(x) && x>=1e-100 && x<=1e100; }
struct Builder {
 Geometry g;
 std::vector<PointId> p;
 void point(Vec3 v) { auto r=g.add_point(v); if(auto e=std::get_if<Error>(&r)) throw *e; p.push_back(std::get<PointId>(r)); }
 void face(std::initializer_list<unsigned> ids) { std::vector<PointId> f; for(auto i:ids) f.push_back(p.at(i)); auto r=g.add_polygon(f); if(auto e=std::get_if<Error>(&r)) throw *e; }
};
template<class F> Result<Geometry> build(F f) { try { Builder b; f(b); if(!b.g.valid()) return Error{ErrorCode::internal_error,"invalid generated topology"}; return std::move(b.g); } catch(const Error& e) { return e; } catch(const std::exception& e) { return Error{ErrorCode::internal_error,e.what()}; } }
}
Result<Geometry> make_box(Vec3 s) {
 if(!positive(s.x)||!positive(s.y)||!positive(s.z)) return invalid();
 return build([&](Builder& b){ for(unsigned i=0;i<8;++i) b.point({(i&1?0.5:-0.5)*s.x,(i&2?0.5:-0.5)*s.y,(i&4?0.5:-0.5)*s.z}); b.face({0,2,3,1}); b.face({4,5,7,6}); b.face({0,1,5,4}); b.face({2,6,7,3}); b.face({0,4,6,2}); b.face({1,3,7,5}); });
}
Result<Geometry> make_grid(double w,double d,unsigned c,unsigned r) {
 if(!positive(w)||!positive(d)||!c||!r||c>63||r>63) return invalid();
 return build([&](Builder& b){ for(unsigned j=0;j<=r;++j) for(unsigned i=0;i<=c;++i) b.point({w*(double(i)/c-.5),0,d*(double(j)/r-.5)}); for(unsigned j=0;j<r;++j) for(unsigned i=0;i<c;++i) { unsigned a=j*(c+1)+i; b.face({a,a+c+1,a+c+2,a+1}); } });
}
Result<Geometry> make_uv_sphere(double radius,unsigned s,unsigned r) {
 if(!positive(radius)||s<3||s>64||r<2||r>64) return invalid();
 return build([&](Builder& b){ b.point({0,radius,0}); for(unsigned j=1;j<r;++j) { double t=std::numbers::pi*j/r; for(unsigned i=0;i<s;++i) { double a=2*std::numbers::pi*i/s; b.point({radius*std::sin(t)*std::cos(a),radius*std::cos(t),radius*std::sin(t)*std::sin(a)}); } } unsigned bottom=1+(r-1)*s; b.point({0,-radius,0}); for(unsigned i=0;i<s;++i) { unsigned k=(i+1)%s; b.face({0,1+k,1+i}); for(unsigned j=0;j+2<r;++j) { unsigned a=1+j*s; b.face({a+i,a+k,a+s+k,a+s+i}); } unsigned a=1+(r-2)*s; b.face({a+i,a+k,bottom}); } });
}
}
