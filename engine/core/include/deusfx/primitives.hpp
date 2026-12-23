#pragma once
#include "deusfx/geometry.hpp"
namespace deusfx {
// Reference generators, centered at origin; grid lies in XZ with +Y winding.
Result<Geometry> make_box(Vec3 size);
Result<Geometry> make_grid(double width, double depth, unsigned columns, unsigned rows);
Result<Geometry> make_uv_sphere(double radius, unsigned segments, unsigned rings);
}
