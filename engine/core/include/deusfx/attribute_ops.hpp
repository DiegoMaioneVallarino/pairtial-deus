#pragma once
#include "deusfx/geometry.hpp"
namespace deusfx {
struct AttributeStats { std::size_t count; double min,max,mean; };
Result<Geometry> fill_attribute(const Geometry&,const std::string&,const Value&);
Result<Geometry> map_real_attribute(const Geometry&,const std::string&,double multiplier,double offset);
Result<AttributeStats> attribute_stats(const Geometry&,const std::string&);
// Transfer by matching point UUIDs; all target points must exist in source.
Result<Geometry> transfer_attribute(const Geometry& source,const Geometry& target,const std::string& name);
}
