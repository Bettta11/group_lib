#pragma once

#include <cstddef>
#include <memory>
#include <random>
#include <vector>

#include "group-element.hpp"
#include "permutation.hpp"
#include "stabilizer-chain.hpp"
#include "typedef.hpp"

class Group {
 private:
  const std::shared_ptr<const StabilizerChain>& Data() const;

  std::shared_ptr<const StabilizerChain> data_;

 public:
  Group(std::size_t degree, std::vector<Permutation> generators);

  std::size_t Degree() const;
  std::size_t GeneratorCount() const;
  std::size_t StrongGeneratorsCount() const;
  BigInt Order() const;

  bool Contains(const Permutation& permutation) const;
  GroupElement Element(Permutation permutation) const;
  GroupElement Rebind(const GroupElement& element) const;
  GroupElement Identity() const;
  GroupElement Generator(std::size_t index) const;
  GroupElement StrongGenerator(std::size_t index) const;
  GroupElement RandomElement(std::mt19937_64& rng) const;

  Group GeneratedSubgroup(const std::vector<GroupElement>& generators) const;
  bool IsSubgroupOf(const Group& other) const;
  bool IsNormalSubgroupOf(const Group& other) const;

  bool SameContext(const Group& other) const;
};
