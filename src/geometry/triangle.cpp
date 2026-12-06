#include "geometry/triangle.hpp"

#include <cmath>
#include <utility>

namespace rt {

namespace {

// Below this, a value is treated as zero (rounding errors).
constexpr double kEpsilon = 1e-9;

}  // namespace

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c,
                   std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _material(std::move(material)) {}

std::optional<HitInfo> Triangle::intersect(const Ray& ray) const {
  // Möller-Trumbore: solve origin + t*direction = a + u*edge1 + v*edge2.
  // (u, v) say where the point is inside the triangle: it is inside
  // when u >= 0, v >= 0 and u + v <= 1.
  Vector edge1 = _b - _a;
  Vector edge2 = _c - _a;

  Vector p = ray.direction().cross(edge2);
  double determinant = edge1.dot(p);
  if (std::abs(determinant) < kEpsilon) {
    return std::nullopt;  // the ray is parallel to the triangle
  }
  double inverse = 1.0 / determinant;

  Vector fromA = ray.origin() - _a;
  double u = fromA.dot(p) * inverse;
  if (u < 0.0 || u > 1.0) {
    return std::nullopt;  // outside, beyond edge AC or its opposite corner
  }

  Vector q = fromA.cross(edge1);
  double v = ray.direction().dot(q) * inverse;
  if (v < 0.0 || u + v > 1.0) {
    return std::nullopt;  // outside, beyond edge AB or edge BC
  }

  double t = edge2.dot(q) * inverse;
  if (t <= kEpsilon) {
    return std::nullopt;  // the triangle is behind the ray
  }

  // Perpendicular to the triangle, turned to face the ray.
  Vector normal = edge1.cross(edge2).normalised();
  if (normal.dot(ray.direction()) > 0) {
    normal = normal * -1;
  }

  return HitInfo{t, ray.at(t), normal, _material.get()};
}

}  // namespace rt
