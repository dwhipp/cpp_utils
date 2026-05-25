import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <tuple>
#include <type_traits>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using testing::Eq;
using testing::FieldsAre;

template <int i> constexpr auto Int = std::integral_constant<int, i>{};

constexpr auto zero = Int<0>;
constexpr auto one = Int<1>;
constexpr auto two = Int<2>;
constexpr auto three = Int<3>;

constexpr auto t(auto... i) { return std::tuple{i...}; }

struct PartitionTest : ::testing::Test {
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

TEST_F(PartitionTest, NonEmpty) {
  auto parts = partition(std::tuple{one, two, three});
  EXPECT_THAT(parts.true_tuple, FieldsAre(two));
  EXPECT_THAT(parts.false_tuple, FieldsAre(one, three));
}


TEST_F(PartitionTest, Grep) {
  auto data = std::tuple{zero, one, two, three};
  EXPECT_THAT(tuples::grep<IsEvenP>(data), FieldsAre(zero, two));
}


