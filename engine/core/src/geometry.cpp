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
bool Geometry::valid() const {
    std::unordered_set<PointId,IdHash<PointTag>> ids;
    for(const auto& p:points_) if(!finite(p.position)||p.id.value==Uuid{}||!ids.insert(p.id).second) return false;
    for(const auto& [name,a]:attributes_) {
        if(name.empty()||name=="P"||a.values.size()!=points_.size()) return false;
        for(const auto& v:a.values) if(kind(v)!=kind(a.default_value)) return false;
    } return true;
}
}
