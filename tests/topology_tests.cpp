#include "deusfx/geometry.hpp"
#include <iostream>
using namespace deusfx;
#define CHECK(x) do { if(!(x)) { std::cerr << "failed line " << __LINE__ << '\n'; return 1; } } while(false)
int main(int argc,char** argv) {
 if(argc!=2) return 1;
 Geometry g; std::vector<PointId> p;
 for(int i=0;i<8;++i) p.push_back(std::get<PointId>(g.add_point({double(i&1),double((i>>1)&1),double((i>>2)&1)})));
 auto a=std::get<PrimitiveId>(g.add_polygon({p[0],p[1],p[3],p[2]}));
 std::string c=argv[1];
 if(c=="polygons") { CHECK(g.polygons()[0].vertices.size()==4); CHECK(g.polygons()[0].vertices[0].point==p[0]); CHECK(g.polygons()[0].vertices[0].id!=g.polygons()[0].vertices[1].id); CHECK(std::holds_alternative<PrimitiveId>(g.add_polygon({p[0],p[1],p[4]}))); CHECK(std::holds_alternative<PrimitiveId>(g.add_polygon({p[0],p[1],p[3],p[7],p[6]}))); }
 else if(c=="invalid") { CHECK(std::holds_alternative<Error>(g.add_polygon({p[0],p[1]}))); CHECK(std::holds_alternative<Error>(g.add_polygon({p[0],p[1],p[0]}))); CHECK(std::holds_alternative<Error>(g.add_polygon({p[0],p[1],PointId{}}))); CHECK(std::holds_alternative<Error>(g.add_polygon({p[0],p[1],p[4]},a))); CHECK(std::holds_alternative<Error>(g.add_polygon({p[0],p[1],p[4]},PrimitiveId{}))); CHECK(g.polygons().size()==1); }
 else if(c=="cube") { for(auto f:std::vector<std::vector<int>>{{4,6,7,5},{0,4,5,1},{2,3,7,6},{0,2,6,4},{1,5,7,3}}) CHECK(std::holds_alternative<PrimitiveId>(g.add_polygon({p[f[0]],p[f[1]],p[f[2]],p[f[3]]}))); CHECK(g.edges().size()==12); CHECK(g.polygons().size()==6); for(auto& e:g.edges()) CHECK(e.uses.size()==2); CHECK(g.adjacent_points(p[0]).size()==3); CHECK(g.incident_polygons(p[0]).size()==3); }
 else if(c=="removal") { CHECK(std::holds_alternative<Error>(g.remove_point(p[0]))); CHECK(std::holds_alternative<int>(g.remove_polygon(a))); CHECK(g.edges().empty()); CHECK(std::holds_alternative<int>(g.remove_point(p[0]))); CHECK(std::holds_alternative<Error>(g.remove_polygon(a))); }
 else if(c=="nonmanifold") { g.add_polygon({p[1],p[0],p[4]}); g.add_polygon({p[0],p[1],p[5]}); bool found=false; for(auto& e:g.edges()) if(e.uses.size()==3) found=true; CHECK(found); }
 else if(c=="copy") { auto copy=g; CHECK(copy.polygons()[0].vertices[0].id==g.polygons()[0].vertices[0].id); copy.remove_polygon(a); CHECK(g.polygons().size()==1); CHECK(copy.valid()); }
 else return 1;
 CHECK(g.valid()); return 0;
}
