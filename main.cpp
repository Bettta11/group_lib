
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "group.hpp"

Permutation ReadPermutation(std::istream& in, std::size_t degree) {
  std::vector<PointId> images(degree);

  for (PointId& image : images) {
    if (!(in >> image)) {
      throw std::invalid_argument("Invalid permutation input");
    }
  }

  return Permutation(std::move(images));
}

void Execute(const Group& group, std::mt19937_64& rng,
             const std::string& line) {
  std::istringstream in(line);
  std::string command;
  in >> command;

  if (command == "order") {
    std::cout << group.Order() << '\n';
  } else if (command == "contains") {
    std::cout << std::boolalpha
              << group.Contains(ReadPermutation(in, group.Degree())) << '\n';
  } else if (command == "random") {
    group.RandomElement(rng).AsPermutation().Write(std::cout);
    std::cout << '\n';
  } else if (command == "generator") {
    std::size_t index;
    if (!(in >> index)) {
      throw std::invalid_argument("Expected generator index");
    }
    group.Generator(index).AsPermutation().Write(std::cout);
    std::cout << '\n';
  } else if (command == "multiply") {
    std::size_t i;
    std::size_t j;
    if (!(in >> i >> j)) {
      throw std::invalid_argument("Expected two generator indices");
    }

    GroupElement result = group.Generator(i) * group.Generator(j);
    result.AsPermutation().Write(std::cout);
    std::cout << '\n';
  } else if (command == "subgroup") {
    std::size_t count;
    if (!(in >> count)) {
      throw std::invalid_argument("Expected generator count");
    }

    std::vector<GroupElement> generators;
    for (std::size_t i = 0; i < count; ++i) {
      std::size_t index;
      if (!(in >> index)) {
        throw std::invalid_argument("Expected generator index");
      }
      generators.push_back(group.Generator(index));
    }

    Group subgroup = group.GeneratedSubgroup(generators);
    std::cout << "Order: " << subgroup.Order() << '\n';
    std::cout << "Normal: " << std::boolalpha
              << subgroup.IsNormalSubgroupOf(group) << '\n';
  } else if (command == "strong_generator_count") {
    std::cout << group.StrongGeneratorsCount() << '\n';
  } else if (command == "strong_generator") {
    std::size_t index;
    if (!(in >> index)) {
      throw std::invalid_argument("Expected strong generator index");
    }

    group.StrongGenerator(index).AsPermutation().Write(std::cout);
    std::cout << '\n';
  }

  else if (!command.empty()) {
    std::cerr << "Unknown command: " << command << '\n';
  }
}

int main() {
  try {
    PointId degree;
    std::size_t count;

    if (!(std::cin >> degree >> count)) {
      return 1;
    }

    std::vector<Permutation> generators;
    for (std::size_t i = 0; i < count; ++i) {
      generators.push_back(ReadPermutation(std::cin, degree));
    }

    Group group(degree, std::move(generators));
    std::mt19937_64 rng(std::random_device{}());

    std::string line;
    std::getline(std::cin, line);

    while (std::cout << "group> " && std::getline(std::cin, line)) {
      if (line == "exit") {
        break;
      }

      try {
        Execute(group, rng, line);
      } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
      }
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
}
