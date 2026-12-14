#include "stabilizer-chain.hpp"

#include <stdexcept>
#include <utility>

#include "schreier-sims-builder.hpp"

StabilizerChain::StabilizerChain(std::size_t degree,
                                 std::vector<Permutation> generators)
    : StabilizerChain(SchreierSimsBuilder::Build(degree, generators)) {
  generators_ = std::move(generators);
}

std::size_t StabilizerChain::Degree() const { return degree_; }

std::size_t StabilizerChain::GeneratorCount() const {
  return generators_.size();
}

Permutation StabilizerChain::Generator(std::size_t index) const {
  return generators_.at(index);
}

const std::vector<Permutation>& StabilizerChain::Generators() const {
  return generators_;
}

std::size_t StabilizerChain::StrongGeneratorCount() const {
  return strong_generators_.size();
}

Permutation StabilizerChain::StrongGenerator(std::size_t index) const {
  return strong_generators_.at(index);
}

const std::vector<Permutation>& StabilizerChain::StrongGenerators() const {
  return strong_generators_;
}

BigInt StabilizerChain::Order() const {
  BigInt result = 1;

  for (const Level& level : levels_) {
    result *= level.orbit.size();
  }

  return result;
}

Permutation StabilizerChain::SiftFrom(const Permutation& value,
                                      std::size_t first_level) const {
  if (value.Degree() != degree_) {
    throw std::invalid_argument("Different permutation degrees");
  }

  Permutation residue = value;

  for (std::size_t i = first_level; i < levels_.size(); ++i) {
    const Level& level = levels_[i];

    PointId point = residue.Image(level.base_point);

    const std::optional<Permutation>& rep = level.representatives[point];

    if (!rep) {
      return residue;
    }

    residue = rep->Inverse() * residue;
  }

  return residue;
}

bool StabilizerChain::Contains(const Permutation& value) const {
  if (value.Degree() != degree_) {
    return false;
  }

  return SiftFrom(value, 0).IsIdentity();
}

Permutation StabilizerChain::RandomElement(std::mt19937_64& rng) const {
  Permutation result = Permutation(degree_);

  for (const Level& level : levels_) {
    std::uniform_int_distribution<std::size_t> distribution(
        0, level.orbit.size() - 1);

    PointId point = level.orbit[distribution(rng)];

    result *= *level.representatives[point];
  }

  return result;
}