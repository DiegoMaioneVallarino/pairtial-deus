#include "deusfx/geometry_ops.hpp"
#include <cmath>
#include <algorithm>
namespace deusfx {
namespace {
Error invalid(const char* message) { return {ErrorCode::invalid_argument,message}; }
Mat4 pivoted(Mat4 m, Vec3 p) {
 auto& a=m.elements;
 a[3]=p.x-(a[0]*p.x+a[1]*p.y+a[2]*p.z);
 a[7]=p.y-(a[4]*p.x+a[5]*p.y+a[6]*p.z);
 a[11]=p.z-(a[8]*p.x+a[9]*p.y+a[10]*p.z);
 return m;
}
}
Result<Geometry> transform(const Geometry& source,const Mat4& matrix) {
 const auto& a=matrix.elements;
 if(!std::all_of(a.begin(),a.end(),[](double x){return std::isfinite(x);}) || a[12]!=0 || a[13]!=0 || a[14]!=0 || a[15]!=1) return invalid("expected finite affine matrix");
 Geometry result=source;
 for(const auto& p:source.points()) {
  const auto [x,y,z]=p.position;
  auto r=result.set_position(p.id,{a[0]*x+a[1]*y+a[2]*z+a[3],a[4]*x+a[5]*y+a[6]*z+a[7],a[8]*x+a[9]*y+a[10]*z+a[11]});
  if(auto e=std::get_if<Error>(&r)) return *e;
 }
 return result;
}
Result<Geometry> translate(const Geometry& g,Vec3 p) { Mat4 m; m.elements[3]=p.x; m.elements[7]=p.y; m.elements[11]=p.z; return transform(g,m); }
Result<Geometry> scale(const Geometry& g,Vec3 s,Vec3 p) { Mat4 m; m.elements[0]=s.x; m.elements[5]=s.y; m.elements[10]=s.z; return transform(g,pivoted(m,p)); }
Result<Geometry> rotate(const Geometry& g,Vec3 axis,double radians,Vec3 p) {
 if(!std::isfinite(axis.x)||!std::isfinite(axis.y)||!std::isfinite(axis.z)||!std::isfinite(radians)) return invalid("invalid rotation");
 double max=std::max({std::abs(axis.x),std::abs(axis.y),std::abs(axis.z)});
 if(max==0) return invalid("zero rotation axis");
 double x=axis.x/max,y=axis.y/max,z=axis.z/max,n=std::hypot(x,y,z); x/=n;y/=n;z/=n;
 double c=std::cos(radians),s=std::sin(radians),t=1-c;
 Mat4 m{{t*x*x+c,t*x*y-s*z,t*x*z+s*y,0,t*x*y+s*z,t*y*y+c,t*y*z-s*x,0,t*x*z-s*y,t*y*z+s*x,t*z*z+c,0,0,0,0,1}};
 return transform(g,pivoted(m,p));
}
}
