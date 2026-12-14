#include "permutation.hpp"

#include <algorithm>
#include <cstdint>
#include <ostream>
#include <stdexcept>
#include <vector>

#include "typedef.hpp"

Permutation::Permutation(PointId n) : images_(std::vector<PointId>(n)) {
  for (PointId i = 0; i < n; ++i) {
    images_[i] = i;
  }
}

Permutation::Permutation(std::initializer_list<PointId> list) {
  images_.resize(list.size());

  std::vector<bool> check(list.size());

  std::size_t i = 0;
  for (PointId image : list) {
    if (image >= list.size()) {
      throw std::domain_error("Initializer list argument out of range");
    }
    if (check[image]) {
      throw std::logic_error(
          "Repeating elements in Permutation initializer list");
    }

    check[image] = true;
    images_[i] = image;

    ++i;
  }
}

Permutation::Permutation(std::vector<PointId> list) {
  images_.resize(list.size());

  std::vector<bool> check(list.size());

  std::size_t i = 0;
  for (PointId image : list) {
    if (image >= list.size()) {
      throw std::domain_error("Initializer list argument out of range");
    }
    if (check[image]) {
      throw std::logic_error(
          "Repeating elements in Permutation initializer list");
    }

    check[image] = true;
    images_[i] = image;

    ++i;
  }
}

Permutation Permutation::Inverse() const {
  Permutation result;
  result.images_.resize(images_.size());
  for (PointId i = 0; i < images_.size(); ++i) {
    result.images_[images_[i]] = i;
  }

  return result;
}

Permutation Permutation::operator*(const Permutation& other) const {
  Permutation result;
  std::size_t result_size = std::max(images_.size(), other.images_.size());
  result.images_.resize(result_size);

  for (std::size_t i = 0; i < result_size; ++i) {
    result.images_[i] = Image(other.Image(i));
  }

  return result;
}

Permutation& Permutation::operator*=(const Permutation& other) {
  *this = *this * other;
  return *this;
}

Permutation Permutation::Pow(std::intmax_t exponent) const {
  Permutation result(Degree());
  if (exponent == 0) {
    return result;
  }

  Permutation multiplier(exponent > 0 ? *this : Inverse());

  std::uintmax_t abs_exp = exponent > 0
                              ? static_cast<std::uintmax_t>(exponent)
                              : static_cast<std::uintmax_t>(-(exponent + 1)) + 1;

  while (abs_exp != 0) {
    if ((abs_exp & 1) != 0) {
      result *= multiplier;
    }

    multiplier = multiplier * multiplier;
    abs_exp >>= 1;
  }

  return result;
}

PointId Permutation::Image(PointId point) const {
  if (point >= images_.size()) {
    return point;
  }

  return images_[point];
}

bool Permutation::IsIdentity() const {
  for (PointId i = 0; i < images_.size(); ++i) {
    if (images_[i] != i) {
      return false;
    }
  }

  return true;
}

PointId Permutation::Degree() const { return images_.size(); }

void Permutation::Write(std::ostream& out) const {
  out << '(';
  for (std::size_t i = 0; i < images_.size(); ++i) {
    if (i != 0) {
      out << ' ';
    }
    out << images_[i];
  }
  out << ')';
}
