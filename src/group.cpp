#include "group.hpp"

#include <stdexcept>
#include <utility>

#include "stabilizer-chain.hpp"
#include "typedef.hpp"

Group::Group(std::size_t degree, std::vector<Permutation> generators)
    : data_(std::make_shared<const StabilizerChain>(degree,
                                                    std::move(generators))) {}

const std::shared_ptr<const StabilizerChain>& Group::Data() const {
  if (!data_) {
    throw std::logic_error("Group is empty (possibly moved from)");
  }
  return data_;
}

std::size_t Group::Degree() const { return Data()->Degree(); }

std::size_t Group::GeneratorCount() const { return Data()->GeneratorCount(); }

std::size_t Group::StrongGeneratorsCount() const {
  return Data()->StrongGeneratorCount();
}

BigInt Group::Order() const { return Data()->Order(); }

bool Group::Contains(const Permutation& permutation) const {
  return Data()->Contains(permutation);
}

GroupElement Group::Element(Permutation permutation) const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  if (!context->Contains(permutation)) {
    throw std::invalid_argument("Permutation is not in this group");
  }
  return GroupElement(context, std::move(permutation));
}

GroupElement Group::Rebind(const GroupElement& element) const {
  const std::shared_ptr<const StabilizerChain>& target = Data();
  std::shared_ptr<const StabilizerChain> source = element.LockContext();

  if (target == source) {
    return element;
  }
  return Element(element.value_);
}

GroupElement Group::Identity() const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  return GroupElement(context, Permutation(context->Degree()));
}

GroupElement Group::Generator(std::size_t index) const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  return GroupElement(context, context->Generator(index));
}

GroupElement Group::StrongGenerator(std::size_t index) const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  return GroupElement(context, context->StrongGenerator(index));
}

GroupElement Group::RandomElement(std::mt19937_64& rng) const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  return GroupElement(context, context->RandomElement(rng));
}

Group Group::GeneratedSubgroup(
    const std::vector<GroupElement>& generators) const {
  const std::shared_ptr<const StabilizerChain>& context = Data();
  std::vector<Permutation> values;
  values.reserve(generators.size());

  for (const GroupElement& element : generators) {
    if (element.LockContext() != context) {
      throw std::invalid_argument(
          "Subgroup generators must belong to this group context");
    }
    values.push_back(element.value_);
  }

  return Group(context->Degree(), std::move(values));
}

bool Group::IsSubgroupOf(const Group& other) const {
  const std::shared_ptr<const StabilizerChain>& left = Data();
  const std::shared_ptr<const StabilizerChain>& right = other.Data();

  if (left->Degree() != right->Degree()) {
    return false;
  }

  for (const Permutation& generator : left->Generators()) {
    if (!right->Contains(generator)) {
      return false;
    }
  }
  return true;
}

bool Group::IsNormalSubgroupOf(const Group& other) const {
  if (!IsSubgroupOf(other)) {
    return false;
  }

  const std::shared_ptr<const StabilizerChain>& subgroup = Data();
  const std::shared_ptr<const StabilizerChain>& ambient = other.Data();

  for (const Permutation& s : ambient->Generators()) {
    Permutation inverse = s.Inverse();
    for (const Permutation& h : subgroup->Generators()) {
      if (!subgroup->Contains(s * h * inverse)) {
        return false;
      }
    }
  }
  return true;
}

bool Group::SameContext(const Group& other) const {
  return Data() == other.Data();
}
