#include "deusfx/attribute_ops.hpp"
#include <iostream>
#include <limits>
using namespace deusfx;
#define CHECK(x) do {if(!(x)){std::cerr<<"line "<<__LINE__<<'\n';return 1;}}while(false)
int main(int argc,char** argv){
 if(argc!=2)return 1;std::string c=argv[1];Geometry g;auto a=std::get<PointId>(g.add_point({}));auto b=std::get<PointId>(g.add_point({1,0,0}));g.add_attribute("mass",2.0);g.set_attribute(b,"mass",4.0);
 if(c=="schema"){CHECK(std::holds_alternative<int>(g.rename_attribute("mass","weight")));CHECK(!g.attributes().contains("mass"));CHECK(std::get<double>(g.attributes().at("weight").values[1])==4);CHECK(std::holds_alternative<Error>(g.rename_attribute("weight","P")));CHECK(std::holds_alternative<int>(g.remove_attribute("weight")));CHECK(g.valid());}
 else if(c=="fill"){auto o=std::get<Geometry>(fill_attribute(g,"mass",8.0));CHECK(std::get<double>(o.attributes().at("mass").values[1])==8);CHECK(std::get<double>(g.attributes().at("mass").values[1])==4);CHECK(o.points()[0].id==a);CHECK(std::get<double>(o.attributes().at("mass").default_value)==2);CHECK(std::holds_alternative<Error>(fill_attribute(g,"mass",true)));}
 else if(c=="mapping"){auto o=std::get<Geometry>(map_real_attribute(g,"mass",2,1));CHECK(std::get<double>(o.attributes().at("mass").values[0])==5);CHECK(std::get<double>(o.attributes().at("mass").values[1])==9);CHECK(std::holds_alternative<Error>(map_real_attribute(g,"mass",std::numeric_limits<double>::max(),0)));}
 else if(c=="stats"){auto s=std::get<AttributeStats>(attribute_stats(g,"mass"));CHECK(s.count==2&&s.min==2&&s.max==4&&s.mean==3);g.set_attribute(a,"mass",std::numeric_limits<double>::infinity());CHECK(std::holds_alternative<Error>(attribute_stats(g,"mass")));Geometry empty;empty.add_attribute("mass",0.0);CHECK(std::holds_alternative<Error>(attribute_stats(empty,"mass")));}
 else if(c=="transfer"){Geometry t;t.add_point({},b);t.add_point({},a);auto o=std::get<Geometry>(transfer_attribute(g,t,"mass"));CHECK(std::get<double>(o.attributes().at("mass").values[0])==4);CHECK(std::get<double>(o.attributes().at("mass").values[1])==2);CHECK(t.attributes().empty());t.add_point({});CHECK(std::holds_alternative<Error>(transfer_attribute(g,t,"mass")));}
 else if(c=="invalid"){CHECK(std::holds_alternative<Error>(g.replace_attribute("mass",{1.0})));CHECK(std::holds_alternative<Error>(g.replace_attribute("mass",{1.0,true})));CHECK(std::holds_alternative<Error>(g.remove_attribute("P")));CHECK(g.valid());CHECK(std::get<double>(g.attributes().at("mass").values[1])==4);}
 else return 1;return 0;
}
