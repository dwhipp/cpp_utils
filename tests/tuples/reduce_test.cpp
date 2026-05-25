import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <format>
#include <string>
#include <tuple>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(ReduceTest, Simple) {
  using SumMonoid = tuples::Monoid<[](int a, int b) { return a + b; }, 0>;

  std::tuple data = {1, 2, 3, 4};
  EXPECT_EQ(tuples::reduce<SumMonoid>(data), 10);
}

TEST(ReduceTest, LeftAssoc) {
  using ParenLeftMonoid =
      tuples::Monoid<[](auto a, auto b) { return std::format("({}{})", a, b); },
                     0, tuples::Associative::Left>;

  std::tuple data = {1, 2, 3};
  EXPECT_EQ(tuples::reduce<ParenLeftMonoid>(data), "(((01)2)3)");
}

TEST(ReduceTest, RightAssoc) {
  using ParenRightMonoid =
      tuples::Monoid<[](auto a, auto b) { return std::format("({}{})", a, b); },
                     0, tuples::Associative::Right>;

  std::tuple data = {1, 2, 3};
  EXPECT_EQ(tuples::reduce<ParenRightMonoid>(data), "(1(2(30)))");
}
