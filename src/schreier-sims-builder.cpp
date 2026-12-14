
#include "schreier-sims-builder.hpp"

#include <stdexcept>
#include <utility>

SchreierSimsBuilder::SchreierSimsBuilder(std::size_t degree) : chain_(degree) {
  for (std::size_t point = 0; point < degree; ++point) {
    StabilizerChain::Level level;
    level.base_point = point;
    level.orbit.push_back(point);
    level.representatives.resize(degree);
    level.representatives[point] = Permutation(degree);

    chain_.levels_.push_back(std::move(level));
  }
}

PointId SchreierSimsBuilder::FirstMovedPoint(const Permutation& permutation) {
  for (PointId i = 0; i < permutation.Degree(); ++i) {
    if (permutation.Image(i) != i) {
      return i;
    }
  }

  throw std::logic_error("Identity residue cannot be inserted");
}

void SchreierSimsBuilder::ExtendPoint(std::size_t level_id, PointId point,
                                      std::size_t generator_id) {
  StabilizerChain::Level& level = chain_.levels_[level_id];

  const Permutation& generator = chain_.strong_generators_[generator_id];

  const PointId image = generator.Image(point);

  if (level.representatives[image]) {
    return;
  }

  level.representatives[image] = generator * *level.representatives[point];

  level.orbit.push_back(image);
}

void SchreierSimsBuilder::ExtendOrbit(std::size_t level_id,
                                      std::size_t generator_id) {
  StabilizerChain::Level& level = chain_.levels_[level_id];

  const PointId old_size = level.orbit.size();
  level.generator_ids.push_back(generator_id);

  for (PointId i = 0; i < old_size; ++i) {
    ExtendPoint(level_id, level.orbit[i], generator_id);
  }

  for (PointId i = old_size; i < level.orbit.size(); ++i) {
    const PointId point = level.orbit[i];

    for (std::size_t id : level.generator_ids) {
      ExtendPoint(level_id, point, id);
    }
  }

  for (PointId i = 0; i < old_size; ++i) {
    pending_.push_back({level_id, level.orbit[i], generator_id});
  }

  for (PointId i = old_size; i < level.orbit.size(); ++i) {
    for (std::size_t id : level.generator_ids) {
      pending_.push_back({level_id, level.orbit[i], id});
    }
  }
}

void SchreierSimsBuilder::InsertResidue(Permutation residue) {
  const std::size_t last_level = FirstMovedPoint(residue);

  const std::size_t id = chain_.strong_generators_.size();

  chain_.strong_generators_.push_back(std::move(residue));

  for (std::size_t level = 0; level <= last_level; ++level) {
    ExtendOrbit(level, id);
  }
}

void SchreierSimsBuilder::ProcessPending() {
  while (!pending_.empty()) {
    const Edge edge = pending_.front();
    pending_.pop_front();

    const StabilizerChain::Level& level = chain_.levels_[edge.level];

    const Permutation& generator = chain_.strong_generators_[edge.generator_id];

    const PointId image = generator.Image(edge.point);

    const Permutation schreier = level.representatives[image]->Inverse() *
                                 generator * *level.representatives[edge.point];

    Permutation residue = chain_.SiftFrom(schreier, edge.level + 1);

    if (!residue.IsIdentity()) {
      InsertResidue(std::move(residue));
    }
  }
}

void SchreierSimsBuilder::AddGenerator(const Permutation& generator) {
  if (finished_) {
    throw std::logic_error("Builder already finished");
  }

  if (generator.Degree() != chain_.degree_) {
    throw std::invalid_argument("Different permutation degrees");
  }

  Permutation residue = chain_.SiftFrom(generator, 0);

  if (!residue.IsIdentity()) {
    InsertResidue(std::move(residue));
    ProcessPending();
  }
}

StabilizerChain SchreierSimsBuilder::Finish() {
  if (finished_) {
    throw std::logic_error("Builder already finished");
  }

  finished_ = true;
  return std::move(chain_);
}

StabilizerChain SchreierSimsBuilder::Build(
    std::size_t degree, const std::vector<Permutation>& generators) {
  SchreierSimsBuilder builder(degree);

  for (const Permutation& generator : generators) {
    builder.AddGenerator(generator);
  }

  return builder.Finish();
}
