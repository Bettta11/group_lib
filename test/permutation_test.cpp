#include "permutation.hpp"

#include <gtest/gtest.h>

TEST(PermutationTest, InverseOfThreeCycle) {
  Permutation cycle{1, 2, 0};
  Permutation inverse{2, 0, 1};

  EXPECT_EQ(cycle.Inverse(), inverse);
  EXPECT_EQ(cycle * inverse, Permutation(3));
}

TEST(PermutationTest, CycleIdentityPowers) {
  Permutation cycle{1, 2, 0};

  EXPECT_EQ(cycle.Pow(0), Permutation(3));
  EXPECT_EQ(cycle.Pow(3), Permutation(3));
  EXPECT_EQ(cycle.Pow(6), Permutation(3));
  EXPECT_EQ(cycle.Pow(-3), Permutation(3));
}
