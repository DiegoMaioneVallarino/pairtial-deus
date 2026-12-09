#pragma once
#include "deusfx/core.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <functional>
namespace deusfx {
struct Uuid {
    std::array<std::uint8_t,16> bytes{};
    static Uuid random();
    static std::optional<Uuid> parse(std::string_view text);
    std::string str() const;
    bool operator==(const Uuid&) const = default;
};
struct UuidHash { std::size_t operator()(const Uuid& id) const noexcept; };
template<class Tag> struct Id {
    Uuid value;
    static Id random() { return {Uuid::random()}; }
    bool operator==(const Id&) const = default;
};
using NodeId=Id<struct NodeTag>; using PortId=Id<struct PortTag>;
using TypeId=Id<struct TypeTag>; using AssetId=Id<struct AssetTag>;
template<class Tag> struct IdHash { std::size_t operator()(const Id<Tag>& id) const noexcept { return UuidHash{}(id.value); } };
struct Vec2 { double x{},y{}; bool operator==(const Vec2&) const = default; };
struct Vec3 { double x{},y{},z{}; bool operator==(const Vec3&) const = default; };
struct Vec4 { double x{},y{},z{},w{}; bool operator==(const Vec4&) const = default; };
struct Mat4 { std::array<double,16> elements{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; bool operator==(const Mat4&) const = default; };
struct Quaternion { double x{},y{},z{},w{1}; bool operator==(const Quaternion&) const = default; };
using Value=std::variant<std::monostate,bool,std::int64_t,double,std::string,Vec2,Vec3,Vec4,Mat4,Quaternion>;
enum class ValueKind { null_value, boolean, integer, real, string, vec2, vec3, vec4, mat4, quaternion };
ValueKind kind(const Value& value);
struct TypeDescriptor { TypeId id; std::string name; ValueKind storage; };
class TypeRegistry {
    std::unordered_map<std::string,TypeDescriptor> entries_;
public:
    Result<TypeId> add(TypeDescriptor descriptor);
    std::optional<TypeDescriptor> find(std::string_view name) const;
    std::optional<TypeDescriptor> find(TypeId id) const;
};
}
