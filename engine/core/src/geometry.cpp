#include "deusfx/geometry.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_set>
namespace deusfx {
namespace {
Error invalid(const char* message) { return {ErrorCode::invalid_argument,message}; }
bool finite(Vec3 p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
}
std::optional<std::size_t> Geometry::index(PointId id) const {
    for(std::size_t i=0;i<points_.size();++i) if(points_[i].id==id) return i;
    return std::nullopt;
}
Result<PointId> Geometry::add_point(Vec3 p, PointId id) {
    if(!finite(p)||id.value==Uuid{}||index(id)) return invalid("invalid or duplicate point");
    // Stage all potentially throwing copies before publishing.
    auto points=points_; auto attributes=attributes_;
    points.push_back({id,p});
    for(auto& [name,a]:attributes) a.values.push_back(a.default_value);
    points_.swap(points); attributes_.swap(attributes); return id;
}
Result<int> Geometry::set_position(PointId id, Vec3 p) {
    auto i=index(id); if(!i||!finite(p)) return invalid("invalid point or position");
    points_[*i].position=p; return 0;
}
Result<int> Geometry::remove_point(PointId id) {
    auto i=index(id); if(!i) return invalid("unknown point");
    if(!incident_polygons(id).empty()) return invalid("point referenced by polygon");
    auto points=points_; auto attributes=attributes_;
    points.erase(points.begin()+*i);
    for(auto& [name,a]:attributes) a.values.erase(a.values.begin()+*i);
    points_.swap(points); attributes_.swap(attributes); return 0;
}
Result<int> Geometry::add_attribute(std::string name, Value value) {
    if(name.empty()||name=="P"||attributes_.contains(name)) return invalid("invalid or duplicate attribute");
    PointAttribute a{value,std::vector<Value>(points_.size(),value)};
    attributes_.emplace(std::move(name),std::move(a)); return 0;
}
Result<int> Geometry::set_attribute(PointId id,const std::string& name,Value value) {
    auto i=index(id); auto a=attributes_.find(name);
    if(!i||a==attributes_.end()||kind(value)!=kind(a->second.default_value)) return invalid("invalid point, attribute or type");
    a->second.values[*i].swap(value); return 0;
}
std::optional<Bounds3> Geometry::bounds() const noexcept {
    if(points_.empty()) return std::nullopt;
    Bounds3 b{points_.front().position,points_.front().position};
    for(const auto& p:points_) {
        b.min={std::min(b.min.x,p.position.x),std::min(b.min.y,p.position.y),std::min(b.min.z,p.position.z)};
        b.max={std::max(b.max.x,p.position.x),std::max(b.max.y,p.position.y),std::max(b.max.z,p.position.z)};
    } return b;
}
Result<PrimitiveId> Geometry::add_polygon(const std::vector<PointId>& points, PrimitiveId id) {
    if(points.size()<3 || id.value==Uuid{}) return invalid("invalid polygon");
    for(const auto& p:polygons_) if(p.id==id) return invalid("duplicate primitive");
    std::unordered_set<PointId,IdHash<PointTag>> seen;
    std::unordered_set<VertexId,IdHash<VertexTag>> vertices;
    for(const auto& p:polygons_) for(const auto& v:p.vertices) vertices.insert(v.id);
    Polygon p{id,{}};
    for(auto point:points) {
        if(!index(point)||!seen.insert(point).second) return invalid("unknown or repeated polygon point");
        auto v=VertexId::random();
        if(v.value==Uuid{}||!vertices.insert(v).second) return invalid("vertex identity collision");
        p.vertices.push_back({v,point});
    }
    polygons_.push_back(std::move(p)); return id;
}
Result<int> Geometry::remove_polygon(PrimitiveId id) {
    auto it=std::find_if(polygons_.begin(),polygons_.end(),[&](const auto& p){return p.id==id;});
    if(it==polygons_.end()) return invalid("unknown primitive");
    polygons_.erase(it); return 0;
}
std::vector<GeometryEdge> Geometry::edges() const {
    std::vector<GeometryEdge> result;
    for(const auto& p:polygons_) for(std::size_t i=0;i<p.vertices.size();++i) {
        const auto& a=p.vertices[i]; const auto& b=p.vertices[(i+1)%p.vertices.size()];
        auto it=std::find_if(result.begin(),result.end(),[&](const auto& e){return (e.a==a.point&&e.b==b.point)||(e.a==b.point&&e.b==a.point);});
        EdgeUse use{p.id,a.id,b.id};
        if(it==result.end()) result.push_back({a.point,b.point,{use}}); else it->uses.push_back(use);
    }
    return result;
}
std::vector<PrimitiveId> Geometry::incident_polygons(PointId id) const {
    std::vector<PrimitiveId> result;
    for(const auto& p:polygons_) if(std::any_of(p.vertices.begin(),p.vertices.end(),[&](const auto& v){return v.point==id;})) result.push_back(p.id);
    return result;
}
std::vector<PointId> Geometry::adjacent_points(PointId id) const {
    std::vector<PointId> result;
    for(const auto& e:edges()) { if(e.a==id) result.push_back(e.b); else if(e.b==id) result.push_back(e.a); }
    return result;
}
bool Geometry::valid() const {
    std::unordered_set<PointId,IdHash<PointTag>> ids;
    for(const auto& p:points_) if(!finite(p.position)||p.id.value==Uuid{}||!ids.insert(p.id).second) return false;
    std::unordered_set<PrimitiveId,IdHash<PrimitiveTag>> primitives;
    std::unordered_set<VertexId,IdHash<VertexTag>> vertices;
    for(const auto& p:polygons_) {
        if(p.id.value==Uuid{}||!primitives.insert(p.id).second||p.vertices.size()<3) return false;
        std::unordered_set<PointId,IdHash<PointTag>> seen;
        for(const auto& v:p.vertices) if(v.id.value==Uuid{}||!vertices.insert(v.id).second||!ids.contains(v.point)||!seen.insert(v.point).second) return false;
    }
    for(const auto& [name,a]:attributes_) {
        if(name.empty()||name=="P"||a.values.size()!=points_.size()) return false;
        for(const auto& v:a.values) if(kind(v)!=kind(a.default_value)) return false;
    } return true;
}
}
namespace deusfx {
Result<int> Geometry::remove_attribute(const std::string& name) {
    if (!attributes_.erase(name)) return Error{ErrorCode::invalid_argument,"unknown attribute"};
    return 0;
}
Result<int> Geometry::rename_attribute(const std::string& from, std::string to) {
    auto it=attributes_.find(from);
    if(it==attributes_.end()||to.empty()||to=="P"||attributes_.contains(to)) return Error{ErrorCode::invalid_argument,"invalid rename"};
    attributes_.emplace(std::move(to),it->second); attributes_.erase(it); return 0;
}
Result<int> Geometry::replace_attribute(const std::string& name, std::vector<Value> values) {
    auto it=attributes_.find(name);
    if(it==attributes_.end()||values.size()!=points_.size()) return Error{ErrorCode::invalid_argument,"invalid attribute column"};
    for(const auto& v:values) if(kind(v)!=kind(it->second.default_value)) return Error{ErrorCode::invalid_argument,"attribute type mismatch"};
    it->second.values.swap(values); return 0;
}
}
