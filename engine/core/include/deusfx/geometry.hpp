#pragma once
#include "deusfx/data.hpp"
#include <map>
#include <vector>
namespace deusfx {
using PointId = Id<struct PointTag>;
struct Bounds3 { Vec3 min, max; };
struct Point { PointId id; Vec3 position; };
struct PointAttribute { Value default_value; std::vector<Value> values; };
class Geometry {
    std::vector<Point> points_;
    std::map<std::string, PointAttribute> attributes_;
    std::optional<std::size_t> index(PointId id) const;
public:
    const auto& points() const noexcept { return points_; }
    const auto& attributes() const noexcept { return attributes_; }
    Result<PointId> add_point(Vec3 position, PointId id = PointId::random());
    Result<int> set_position(PointId id, Vec3 position);
    Result<int> remove_point(PointId id);
    Result<int> add_attribute(std::string name, Value default_value);
    Result<int> set_attribute(PointId id, const std::string& name, Value value);
    std::optional<Bounds3> bounds() const noexcept;
    bool valid() const;
};
}
