#pragma once

#include <memory>
#include <optional>

#include "geometry/shape.hpp"
#include "material/material.hpp"
#include "math/vector.hpp"

namespace rt {

// A flat triangle given by its three corners: the building block of
// the partner studios' sets.
class Triangle : public Shape {
 public:
  Triangle(const Vector& a, const Vector& b, const Vector& c,
           std::shared_ptr<const Material> material);

  // Möller-Trumbore algorithm. The normal is turned to face the ray,
  // so the triangle is lit whatever the order of its corners.
  std::optional<HitInfo> intersect(const Ray& ray) const override;

 private:
  Vector _a;
  Vector _b;
  Vector _c;
  std::shared_ptr<const Material> _material;
};

}  // namespace rt
