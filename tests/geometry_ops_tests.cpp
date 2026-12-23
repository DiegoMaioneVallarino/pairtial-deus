#include "deusfx/geometry_ops.hpp"
#include "deusfx/primitives.hpp"
#include <cmath>
#include <limits>
#include <numbers>
#include <iostream>
using namespace deusfx;
#define CHECK(x) do { if(!(x)) { std::cerr << "failed line " << __LINE__ << '\n'; return 1; } } while(false)
bool near(Vec3 a,Vec3 b){return std::hypot(a.x-b.x,a.y-b.y,a.z-b.z)<1e-12;}
int main(int argc,char** argv){
 if(argc!=2)return 1; std::string c=argv[1]; Geometry g; auto id=std::get<PointId>(g.add_point({1,2,3}));
 if(c=="translation"){auto r=std::get<Geometry>(translate(g,{2,-1,4})); CHECK(near(r.points()[0].position,{3,1,7})); CHECK(near(g.points()[0].position,{1,2,3}));}
 else if(c=="rotation"){auto r=std::get<Geometry>(rotate(g,{0,0,2},std::numbers::pi/2,{1,1,0})); CHECK(near(r.points()[0].position,{0,1,3})); auto q=std::get<Geometry>(rotate(g,{0,0,1},std::numbers::pi/2)); CHECK(near(q.points()[0].position,{-2,1,3}));}
 else if(c=="scaling"){auto r=std::get<Geometry>(scale(g,{2,3,-1},{1,1,1})); CHECK(near(r.points()[0].position,{1,4,-1})); auto q=std::get<Geometry>(scale(g,{2,2,2})); CHECK(near(q.points()[0].position,{2,4,6}));}
 else if(c=="affine"){Mat4 m; m.elements[1]=2; m.elements[3]=5; auto r=std::get<Geometry>(transform(g,m)); CHECK(near(r.points()[0].position,{10,2,3})); CHECK(std::get<Geometry>(transform(Geometry{},m)).points().empty());}
 else if(c=="preservation"){g=std::get<Geometry>(make_box({2,2,2})); g.add_attribute("mass",2.0); g.set_attribute(g.points()[0].id,"mass",3.0); auto r=std::get<Geometry>(translate(g,{2,3,4})); CHECK(r.valid()); CHECK(r.edges().size()==12); CHECK(r.attributes().at("mass").values==g.attributes().at("mass").values); for(size_t i=0;i<g.points().size();++i) CHECK(r.points()[i].id==g.points()[i].id); for(size_t i=0;i<g.polygons().size();++i){CHECK(r.polygons()[i].id==g.polygons()[i].id); for(size_t j=0;j<g.polygons()[i].vertices.size();++j){CHECK(r.polygons()[i].vertices[j].id==g.polygons()[i].vertices[j].id); CHECK(r.polygons()[i].vertices[j].point==g.polygons()[i].vertices[j].point);}} CHECK(near(r.bounds()->min,{1,2,3}));}
 else if(c=="invalid"){Mat4 m; m.elements[12]=1; CHECK(std::holds_alternative<Error>(transform(g,m))); CHECK(std::holds_alternative<Error>(rotate(g,{},1))); CHECK(std::holds_alternative<Error>(translate(g,{NAN,0,0}))); g.set_position(id,{std::numeric_limits<double>::max(),0,0}); CHECK(std::holds_alternative<Error>(scale(g,{2,1,1}))); CHECK(g.points()[0].position.x==std::numeric_limits<double>::max());}
 else return 1; return 0;
}
