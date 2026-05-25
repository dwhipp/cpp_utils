import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <tuple>
#include <type_traits>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

template <int i> using int_t = std::integral_constant<int, i>;

TEST(ContainsTest, ValueMatch) {
  std::tuple data = {1, "two", 3.0};
  EXPECT_TRUE(tuples::contains_value(1, data));
  EXPECT_TRUE(tuples::contains_value("two", data));
  EXPECT_TRUE(tuples::contains_value(3.0, data));
  EXPECT_TRUE(tuples::contains_value(3, data));
  EXPECT_FALSE(tuples::contains_value(4, data));
}

TEST(ContainsTest, TypeMatch) {
  std::tuple data = {1, "two", 3.0};
  EXPECT_TRUE(tuples::contains_type<int>(data));
  EXPECT_TRUE(tuples::contains_type<double>(data));
  EXPECT_FALSE(tuples::contains_type<char>(data));
}

TEST(ContainsTest, EquivalentTypeMatch) {

  std::tuple<int_t<12>> data;
  auto IsCongruent = []<typename A, typename B>() {
    return (A::value % B::value) == 0;
  };
  EXPECT_TRUE((tuples::contains_equivalent_type<int_t<3>, IsCongruent>(data)));
  EXPECT_FALSE((tuples::contains_equivalent_type<int_t<5>, IsCongruent>(data)));
}