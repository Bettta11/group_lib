#pragma once

#include <cstdint>
#include <iostream>
#include <vector>

#include "typedef.hpp"

class Permutation {
 private:
  std::vector<PointId> images_;

 public:
  Permutation() = default;
  Permutation(PointId n);
  Permutation(std::initializer_list<PointId> list);
  Permutation(std::vector<PointId> list);

  Permutation Inverse() const;

  Permutation operator*(const Permutation& other) const;

  Permutation& operator*=(const Permutation& other);

  Permutation Pow(std::intmax_t exponent) const;

  bool operator==(const Permutation& other) const = default;

  PointId Image(PointId point) const;

  bool IsIdentity() const;

  PointId Degree() const;

  void Write(std::ostream& out) const;
};