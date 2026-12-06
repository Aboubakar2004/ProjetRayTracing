#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>

#include "geometry/triangle.hpp"
#include "material/flat_shader.hpp"

using Catch::Matchers::WithinAbs;

// All the expected values below are worked out by hand.
// The triangle lies in the plane z = 5, with its right angle at A:
//
//   y
//   2  C
//      |  `.
//   0  A----B  x
//      0   2

namespace {

const rt::Vector A(0, 0, 5);
const rt::Vector B(2, 0, 5);
const rt::Vector C(0, 2, 5);

std::shared_ptr<const rt::Material> green() {
  return std::make_shared<rt::FlatShader>(rt::Colour(0, 1, 0));
}

void requireVector(const rt::Vector& v, double x, double y, double z) {
  REQUIRE_THAT(v.x(), WithinAbs(x, 1e-9));
  REQUIRE_THAT(v.y(), WithinAbs(y, 1e-9));
  REQUIRE_THAT(v.z(), WithinAbs(z, 1e-9));
}

}  // namespace

TEST_CASE("a ray through the triangle hits it", "[triangle]") {
  auto material = green();
  rt::Triangle triangle(A, B, C, material);
  rt::Ray ray(rt::Vector(0.5, 0.5, 0), rt::Vector(0, 0, 1));

  auto hit = triangle.intersect(ray);

  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->t, WithinAbs(5, 1e-9));
  requireVector(hit->point, 0.5, 0.5, 5);
  // (B - A) x (C - A) = (0, 0, 4) points away from the ray,
  // so the normal is turned to face it: (0, 0, -1).
  requireVector(hit->normal, 0, 0, -1);
  REQUIRE(hit->material == material.get());
}

TEST_CASE("the normal faces the ray whatever the order of the corners",
          "[triangle]") {
  rt::Triangle triangle(A, C, B, green());  // corners in the other order
  rt::Ray ray(rt::Vector(0.5, 0.5, 0), rt::Vector(0, 0, 1));

  auto hit = triangle.intersect(ray);

  REQUIRE(hit.has_value());
  requireVector(hit->normal, 0, 0, -1);
}

TEST_CASE("a ray passing beside the triangle misses it", "[triangle]") {
  rt::Triangle triangle(A, B, C, green());
  // Hits the plane z = 5 at (2, 2, 5): outside, since 2 + 2 > 2.
  rt::Ray ray(rt::Vector(2, 2, 0), rt::Vector(0, 0, 1));

  REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("a triangle behind the ray is not hit", "[triangle]") {
  rt::Triangle triangle(A, B, C, green());
  // Starts at z = 10 and goes towards +z: the triangle is at t = -5.
  rt::Ray ray(rt::Vector(0.5, 0.5, 10), rt::Vector(0, 0, 1));

  REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

TEST_CASE("a ray parallel to the triangle misses it", "[triangle]") {
  rt::Triangle triangle(A, B, C, green());
  rt::Ray ray(rt::Vector(0.5, 0.5, 0), rt::Vector(1, 0, 0));

  REQUIRE_FALSE(triangle.intersect(ray).has_value());
}
