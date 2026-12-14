#include "group.hpp"

#include <gtest/gtest.h>

TEST(ContextTest, DiscardsOperationsOnDifferentGroups) {
  Group a(3, {{1, 2, 0}, {1, 0, 2}});
  Group b(3, {{1, 2, 0}, {1, 0, 2}});

  GroupElement a_el = a.Generator(0);
  GroupElement b_el = b.Generator(1);

  EXPECT_ANY_THROW(a_el *= b_el);
}

TEST(ContextTest, ContextCopying) {
  Group a(3, {{1, 2, 0}, {1, 0, 2}});
  Group b = a;

  GroupElement a_el = a.Generator(0);
  GroupElement b_el = b.Generator(1);

  EXPECT_NO_THROW(a_el *= b_el);
}

TEST(ContextTest, ElementInvalidation) {
  Group* a = new Group(3, {{1, 2, 0}, {1, 0, 2}});

  GroupElement a_el = a->Generator(0);

  EXPECT_NO_THROW(a_el = a_el.Inverse());

  delete a;

  EXPECT_ANY_THROW(a_el = a_el.Inverse());
}

TEST(ContextTest, ElementInvalidationWithAdditionalGroup) {
  Group* a = new Group(3, {{1, 2, 0}, {1, 0, 2}});
  Group* b = new Group(*a);

  GroupElement a_el = a->Generator(0);

  EXPECT_NO_THROW(a_el = a_el.Inverse());

  delete a;

  EXPECT_NO_THROW(a_el = a_el.Inverse());

  delete b;

  EXPECT_ANY_THROW(a_el = a_el.Inverse());
}