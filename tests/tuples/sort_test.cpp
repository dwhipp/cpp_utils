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

struct SortTest : ::testing::Test {
  static constexpr auto LessP = []<typename A, typename B>() {
    return A::value < B::value;
  };

  static constexpr auto PairFirstLessP = []<typename A, typename B>() {
    return std::tuple_element_t<0, A>::value <
           std::tuple_element_t<0, B>::value;
    ;
  };
};

TEST_F(SortTest, Simple) {
  auto unsorted = t(three, one, two);
  auto sorted = tuples::sorted<LessP>(unsorted);

  EXPECT_THAT(sorted, FieldsAre(one, two, three));
}

TEST_F(SortTest, Empty) {
  auto unsorted = t();
  auto sorted = tuples::sorted<LessP>(unsorted);

  EXPECT_TRUE(tuples::empty(sorted));
}

TEST_F(SortTest, AlreadySorted) {
  auto unsorted = t(one, two, three);
  auto sorted = tuples::sorted<LessP>(unsorted);

  EXPECT_THAT(sorted, FieldsAre(one, two, three));
}

TEST_F(SortTest, IsStable) {
  auto unsorted = t(std::pair{one, 3}, std::pair{one, 1}, std::pair{one, 5},
                    std::pair{zero, 4}, std::pair{zero, 2});
  auto sorted = tuples::sorted<PairFirstLessP>(unsorted);

  EXPECT_THAT(sorted, FieldsAre(std::pair{zero, 4}, std::pair{zero, 2},
                                std::pair{one, 3}, std::pair{one, 1},
                                std::pair{one, 5}));
}

TEST_F(SortTest, SwapsParity) {
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(one, two, three)), 0);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(one, three, two)), 1);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(two, one, three)), 1);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(two, one, three)), 1);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(three, one, two)), 0);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(three, two, one)), 1);
}

TEST_F(SortTest, SwapsParityEdges) {
  EXPECT_EQ(tuples::swaps_parity<LessP>(t()), 0);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(one)), 0);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(one, two)), 0);
  EXPECT_EQ(tuples::swaps_parity<LessP>(t(two, one)), 1);
}
