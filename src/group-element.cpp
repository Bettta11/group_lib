#include "group-element.hpp"

#include <cstdint>
#include <stdexcept>
#include <utility>

#include "stabilizer-chain.hpp"

GroupElement::GroupElement(const std::shared_ptr<const StabilizerChain>& group,
                           Permutation value)
    : group_(group), value_(std::move(value)) {}

std::shared_ptr<const StabilizerChain> GroupElement::LockContext() const {
  std::shared_ptr<const StabilizerChain> context = group_.lock();
  if (!context) {
    throw std::logic_error("Group context has expired");
  }
  return context;
}

GroupElement GroupElement::operator*(const GroupElement& other) const {
  std::shared_ptr<const StabilizerChain> left = LockContext();
  std::shared_ptr<const StabilizerChain> right = other.LockContext();

  if (left != right) {
    throw std::invalid_argument("Elements belong to different groups");
  }

  return GroupElement(left, value_ * other.value_);
}

GroupElement& GroupElement::operator*=(const GroupElement& other) {
  *this = *this * other;
  return *this;
}

GroupElement GroupElement::Inverse() const {
  std::shared_ptr<const StabilizerChain> context = LockContext();
  return GroupElement(context, value_.Inverse());
}

GroupElement GroupElement::Pow(std::intmax_t exponent) const {
  std::shared_ptr<const StabilizerChain> context = LockContext();

  return GroupElement(context, value_.Pow(exponent));
}

bool GroupElement::operator==(const GroupElement& other) const {
  std::shared_ptr<const StabilizerChain> left = LockContext();
  std::shared_ptr<const StabilizerChain> right = other.LockContext();

  if (left != right) {
    throw std::invalid_argument("Elements belong to different groups");
  }

  return value_ == other.value_;
}

bool GroupElement::IsIdentity() const {
  LockContext();
  return value_.IsIdentity();
}

Permutation GroupElement::AsPermutation() const {
  LockContext();
  return value_;
}
