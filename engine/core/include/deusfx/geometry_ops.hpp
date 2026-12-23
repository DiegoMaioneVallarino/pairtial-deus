#pragma once
#include "deusfx/geometry.hpp"
namespace deusfx {
// Row-major affine matrix, column vectors; positions only.
Result<Geometry> transform(const Geometry&, const Mat4&);
Result<Geometry> translate(const Geometry&, Vec3 offset);
Result<Geometry> scale(const Geometry&, Vec3 factors, Vec3 pivot = {});
// Right-handed axis-angle rotation, radians.
Result<Geometry> rotate(const Geometry&, Vec3 axis, double radians, Vec3 pivot = {});
}
