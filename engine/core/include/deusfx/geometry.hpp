#pragma once
#include "deusfx/data.hpp"
#include <map>
#include <vector>
namespace deusfx {
using PointId = Id<struct PointTag>;
using VertexId = Id<struct VertexTag>;
using PrimitiveId = Id<struct PrimitiveTag>;
struct Vertex { VertexId id; PointId point; };
struct Polygon { PrimitiveId id; std::vector<Vertex> vertices; };
struct EdgeUse { PrimitiveId primitive; VertexId from, to; };
struct GeometryEdge { PointId a,b; std::vector<EdgeUse> uses; };
struct Bounds3 { Vec3 min, max; };
struct Point { PointId id; Vec3 position; };
struct PointAttribute { Value default_value; std::vector<Value> values; };
class Geometry {
    std::vector<Point> points_;
    std::vector<Polygon> polygons_;
    std::map<std::string, PointAttribute> attributes_;
    std::optional<std::size_t> index(PointId id) const;
public:
    const auto& polygons() const noexcept { return polygons_; }
    Result<PrimitiveId> add_polygon(const std::vector<PointId>& points, PrimitiveId id = PrimitiveId::random());
    Result<int> remove_polygon(PrimitiveId id);
    std::vector<GeometryEdge> edges() const;
    std::vector<PrimitiveId> incident_polygons(PointId id) const;
    std::vector<PointId> adjacent_points(PointId id) const;
    const auto& points() const noexcept { return points_; }
    const auto& attributes() const noexcept { return attributes_; }
    Result<PointId> add_point(Vec3 position, PointId id = PointId::random());
    Result<int> set_position(PointId id, Vec3 position);
    Result<int> remove_point(PointId id);
    Result<int> add_attribute(std::string name, Value default_value);
    Result<int> set_attribute(PointId id, const std::string& name, Value value);
    Result<int> remove_attribute(const std::string& name);
    Result<int> rename_attribute(const std::string& from, std::string to);
    Result<int> replace_attribute(const std::string& name, std::vector<Value> values);
    std::optional<Bounds3> bounds() const noexcept;
    bool valid() const;
};
}
