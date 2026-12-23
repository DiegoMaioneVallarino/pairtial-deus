#include "deusfx/primitives.hpp"
#include <cmath>
#include <iostream>
#include <limits>
using namespace deusfx;
#define CHECK(x) do { if(!(x)) { std::cerr << "failed line " << __LINE__ << '\n'; return 1; } } while(false)
bool closed(const Geometry& g) { for(auto& e:g.edges()) { if(e.uses.size()!=2) return false; } return true; }
int main(int argc,char** argv) {
 if(argc!=2) return 1; std::string c=argv[1];
 if(c=="box") { auto g=std::get<Geometry>(make_box({2,4,6})); CHECK(g.valid()); CHECK(g.points().size()==8); CHECK(g.polygons().size()==6); CHECK(g.edges().size()==12); CHECK(closed(g)); CHECK(g.bounds()->min.x==-1 && g.bounds()->max.z==3); }
 else if(c=="grid") { auto g=std::get<Geometry>(make_grid(4,6,3,2)); CHECK(g.valid()); CHECK(g.points().size()==12); CHECK(g.polygons().size()==6); CHECK(g.edges().size()==17); unsigned boundary=0; for(auto& e:g.edges()) if(e.uses.size()==1) ++boundary; CHECK(boundary==10); CHECK(g.bounds()->min.z==-3); }
 else if(c=="sphere") { auto g=std::get<Geometry>(make_uv_sphere(2,8,4)); CHECK(g.valid()); CHECK(g.points().size()==26); CHECK(g.polygons().size()==32); CHECK(g.edges().size()==56); CHECK(closed(g)); for(auto& p:g.points()) CHECK(std::abs(std::hypot(p.position.x,p.position.y,p.position.z)-2)<1e-12); }
 else if(c=="invalid") { CHECK(std::holds_alternative<Error>(make_box({0,1,1}))); CHECK(std::holds_alternative<Error>(make_grid(1,1,0,1))); CHECK(std::holds_alternative<Error>(make_grid(1,1,64,1))); CHECK(std::holds_alternative<Error>(make_uv_sphere(1,2,4))); CHECK(std::holds_alternative<Error>(make_uv_sphere(std::numeric_limits<double>::infinity(),8,4))); }
 else if(c=="winding") { for(auto g:{std::get<Geometry>(make_box({2,2,2})),std::get<Geometry>(make_uv_sphere(1,8,4)),std::get<Geometry>(make_grid(2,2,2,2))}) { for(auto& f:g.polygons()) { auto pos=[&](unsigned i){for(auto& p:g.points()) if(p.id==f.vertices[i].point) return p.position; return Vec3{};}; auto a=pos(0),b=pos(1),d=pos(2); Vec3 u{b.x-a.x,b.y-a.y,b.z-a.z},v{d.x-a.x,d.y-a.y,d.z-a.z}; Vec3 n{u.y*v.z-u.z*v.y,u.z*v.x-u.x*v.z,u.x*v.y-u.y*v.x}; CHECK(g.bounds()->max.y==0 ? n.y>0 : n.x*a.x+n.y*a.y+n.z*a.z>0); } } }
 else return 1; return 0;
}
