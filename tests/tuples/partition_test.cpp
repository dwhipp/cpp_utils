import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <tuple>
#include <type_traits>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using testing::Eq;
using testing::FieldsAre;


struct PartitionTest : ::testing::Test {
  template <int i>
  static constexpr auto Int = std::integral_constant<int, i>{};

  static constexpr auto IsEvenP = []<typename V>() {
    return V::value % 2 == 0;
  };

  constexpr auto partition(auto tuple_in) {
    return tuples::partition<IsEvenP>(tuple_in);
  }
};

TEST_F(PartitionTest, Empty) {
  auto parts = partition(std::tuple<>{});
  EXPECT_TRUE(tuples::empty(parts.true_tuple));
  EXPECT_TRUE(tuples::empty(parts.false_tuple));
}