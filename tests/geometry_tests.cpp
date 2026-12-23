#include "deusfx/geometry.hpp"
#include <limits>
#include <iostream>
using namespace deusfx;
#define CHECK(x) do { if(!(x)) { std::cerr << "failed line " << __LINE__ << '\n'; return 1; } } while(false)
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    std::string c=argv[1]; Geometry g;
    auto a=std::get<PointId>(g.add_point({-1,2,3}));
    if(c=="points") {
        CHECK(std::holds_alternative<Error>(g.add_point({},a)));
        CHECK(std::holds_alternative<Error>(g.add_point({},PointId{})));
        CHECK(std::holds_alternative<Error>(g.add_point({0,0,std::numeric_limits<double>::infinity()})));
        CHECK(g.points().size()==1); CHECK(g.valid());
    } else if(c=="defaults") {
        CHECK(std::holds_alternative<int>(g.add_attribute("mass",2.0)));
        auto b=std::get<PointId>(g.add_point({}));
        CHECK(g.attributes().at("mass").values.size()==2);
        CHECK(std::get<double>(g.attributes().at("mass").values[1])==2);
        CHECK(std::holds_alternative<int>(g.set_attribute(b,"mass",3.0))); CHECK(g.valid());
    } else if(c=="types") {
        CHECK(std::holds_alternative<int>(g.add_attribute("label",std::string("x"))));
        CHECK(std::holds_alternative<Error>(g.add_attribute("label",1.0)));
        CHECK(std::holds_alternative<Error>(g.add_attribute("P",Vec3{})));
        CHECK(std::holds_alternative<Error>(g.set_attribute(a,"label",1.0)));
        CHECK(std::get<std::string>(g.attributes().at("label").values[0])=="x");
    } else if(c=="removal") {
        auto b=std::get<PointId>(g.add_point({})); g.add_attribute("mass",2.0); g.set_attribute(b,"mass",9.0);
        CHECK(std::holds_alternative<int>(g.remove_point(a))); CHECK(g.points()[0].id==b);
        CHECK(std::get<double>(g.attributes().at("mass").values[0])==9); CHECK(g.valid());
        CHECK(std::holds_alternative<Error>(g.remove_point(a)));
    } else if(c=="bounds") {
        CHECK(!Geometry{}.bounds()); auto b=std::get<PointId>(g.add_point({4,-2,0}));
        CHECK((g.bounds()->min==Vec3{-1,-2,0})); CHECK((g.bounds()->max==Vec3{4,2,3}));
        CHECK(std::holds_alternative<int>(g.set_position(b,{0,0,0}))); CHECK(g.bounds()->max.x==0);
        CHECK(std::holds_alternative<Error>(g.set_position(b,{0,0,std::numeric_limits<double>::quiet_NaN()})));
    } else if(c=="copy") {
        g.add_attribute("mass",2.0); Geometry copy=g; copy.set_attribute(a,"mass",7.0); copy.remove_point(a);
        CHECK(g.points().size()==1); CHECK(std::get<double>(g.attributes().at("mass").values[0])==2); CHECK(copy.valid());
    } else return 1;
    return 0;
}
