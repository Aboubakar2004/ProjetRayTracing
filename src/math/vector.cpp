#include "math/vector.hpp"

#include <cmath>

namespace rt {

Vector::Vector(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector::x() const { return _x; }
double Vector::y() const { return _y; }
double Vector::z() const { return _z; }

Vector Vector::operator+(const Vector& other) const {
  return Vector(_x + other._x, _y + other._y, _z + other._z);
}

Vector Vector::operator-(const Vector& other) const {
  return Vector(_x - other._x, _y - other._y, _z - other._z);
}

Vector Vector::operator*(double scalar) const {
  return Vector(_x * scalar, _y * scalar, _z * scalar);
}

double Vector::dot(const Vector& other) const {
  return _x * other._x + _y * other._y + _z * other._z;
}

Vector Vector::cross(const Vector& other) const {
  return Vector(_y * other._z - _z * other._y,
                _z * other._x - _x * other._z,
                _x * other._y - _y * other._x);
}

Vector Vector::normalised() const {
  double length = std::sqrt(_x * _x + _y * _y + _z * _z);
  return Vector(_x / length, _y / length, _z / length);
}

Vector operator*(double scalar, const Vector& v) {
  return v * scalar;
}

}  // namespace rt
