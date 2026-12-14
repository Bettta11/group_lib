#pragma once

#include <cstddef>
#include <optional>
#include <random>
#include <vector>

#include "permutation.hpp"
#include "typedef.hpp"

class SchreierSimsBuilder;

class StabilizerChain {
 private:
  struct Level {
    PointId base_point = 0;
    std::vector<std::size_t> generator_ids;
    std::vector<PointId> orbit;
    std::vector<std::optional<Permutation>> representatives;
  };

  explicit StabilizerChain(std::size_t degree) : degree_(degree) {}

  Permutation SiftFrom(const Permutation& value, std::size_t first_level) const;

  std::size_t degree_;
  std::vector<Permutation> generators_;
  std::vector<Permutation> strong_generators_;
  std::vector<Level> levels_;

  friend class SchreierSimsBuilder;

 public:
  StabilizerChain(std::size_t degree, std::vector<Permutation> generators);

  std::size_t Degree() const;
  std::size_t GeneratorCount() const;
  BigInt Order() const;
  bool Contains(const Permutation& value) const;
  Permutation RandomElement(std::mt19937_64& rng) const;

  Permutation Generator(std::size_t index) const;
  const std::vector<Permutation>& Generators() const;

  std::size_t StrongGeneratorCount() const;
  Permutation StrongGenerator(std::size_t index) const;
  const std::vector<Permutation>& StrongGenerators() const;
};
