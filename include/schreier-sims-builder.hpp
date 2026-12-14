
#pragma once

#include <cstddef>
#include <deque>
#include <vector>

#include "stabilizer-chain.hpp"

class SchreierSimsBuilder {
 public:
  explicit SchreierSimsBuilder(std::size_t degree);

  void AddGenerator(const Permutation& generator);
  StabilizerChain Finish();

  static StabilizerChain Build(std::size_t degree,
                               const std::vector<Permutation>& generators);

 private:
  struct Edge {
    std::size_t level;
    PointId point;
    std::size_t generator_id;
  };

  static PointId FirstMovedPoint(const Permutation& permutation);

  void ExtendPoint(std::size_t level, PointId point, std::size_t generator_id);

  void ExtendOrbit(std::size_t level, std::size_t generator_id);

  void InsertResidue(Permutation residue);
  void ProcessPending();

  StabilizerChain chain_;
  std::deque<Edge> pending_;
  bool finished_ = false;
};
