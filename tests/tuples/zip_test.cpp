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

struct ZipTest : ::testing::Test {
  static constexpr auto LessP = []<typename A, typename B>() {
    return A::value < B::value;
  };

  constexpr auto zip(auto t1, auto t2) {
    return tuples::zip<LessP, zero>(t1, t2);
  }
};

TEST_F(ZipTest, EqualInputsLen1) {
  auto t1 = t(one);
  auto t2 = t(one);
  auto zipped = zip(t1, t2);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(1));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one)));
}


TEST_F(ZipTest, EqualInputsLen2) {
  auto t1 = t(one, two);
  auto t2 = t(one, two);
  auto zipped = zip(t1, t2);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(two, two)));
}

TEST_F(ZipTest, EqualInputsLen2ReturnsOrdered) {
  auto t1 = t(one, two);
  auto t2 = t(two, one);
  auto zipped = zip(t1, t2);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(two, two)));
}

TEST_F(ZipTest, InitialMissingFromFirst) {
  auto t1 = t(two);
  auto t2 = t(one, two);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(zero, one), FieldsAre(two, two)));
}


TEST_F(ZipTest, MiddleMissingFromFirst) {
  auto t1 = t(one, three);
  auto t2 = t(one, two, three);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(3));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(zero, two), FieldsAre(three, three)));
}


TEST_F(ZipTest, FinalMissingFromFirst) {
  auto t1 = t(one);
  auto t2 = t(one, two);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(zero, two)));
}


TEST_F(ZipTest, InitialMissingFromSecond) {
  auto t1 = t(one, two);
  auto t2 = t(two);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, zero), FieldsAre(two, two)));
}

TEST_F(ZipTest, MiddleMissingFromSecond) {
  auto t1 = t(one, two, three);
  auto t2 = t(one, three);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(3));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(two, zero), FieldsAre(three, three)));
}

TEST_F(ZipTest, FinalMissingFromSecond) {
  auto t1 = t(one, two);
  auto t2 = t(one);

  auto zipped = zip(t1, t2);
  // static_assert(zipped);

  EXPECT_THAT(std::tuple_size_v<decltype(zipped)>, Eq(2));
  EXPECT_THAT(zipped, FieldsAre(FieldsAre(one, one), FieldsAre(two, zero)));
}

TEST(Unzip, Simple) {
  auto zipped = t(t(1, 2), t(3, 4));
  auto [a, b] = tuples::unzip(zipped);
  EXPECT_THAT(a, FieldsAre(1, 3));
  EXPECT_THAT(b, FieldsAre(2, 4));
}

TEST(Unzip, Null) {
  auto zipped = t();
  auto [a, b] = tuples::unzip(zipped);
  EXPECT_TRUE(tuples::empty(a));
  EXPECT_TRUE(tuples::empty(b));
}
