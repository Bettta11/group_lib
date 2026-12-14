#pragma once

#include <cstdint>
#include <memory>

#include "permutation.hpp"
#include "stabilizer-chain.hpp"

class Group;

class GroupElement : Permutation {
 private:
  friend class Group;

  GroupElement(const std::shared_ptr<const StabilizerChain>& group,
               Permutation value);

  std::shared_ptr<const StabilizerChain> LockContext() const;

  std::weak_ptr<const StabilizerChain> group_;
  Permutation value_;

 public:
  GroupElement operator*(const GroupElement& other) const;
  GroupElement& operator*=(const GroupElement& other);
  GroupElement Inverse() const;
  GroupElement Pow(std::intmax_t exponent) const;

  bool operator==(const GroupElement& other) const;
  bool IsIdentity() const;
  Permutation AsPermutation() const;
};
