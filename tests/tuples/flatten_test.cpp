import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <tuple>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using testing::FieldsAre;

TEST(FlattenTest, Empty) {
  auto flattened = tuples::flatten(std::tuple<std::tuple<>>{});
  EXPECT_TRUE(tuples::empty(flattened));
}

TEST(FlattenTest, Simple) {
  std::tuple data = {std::tuple{1, 2}, std::tuple{3, 4}};
  auto flattened = tuples::flatten(data);
  EXPECT_THAT(flattened, FieldsAre(1, 2, 3, 4));
}

TEST(FlattenTest, SquashesInnerEmpty) {
  std::tuple data = {std::tuple{}, std::tuple{1, 2}, std::tuple{}, std::tuple{3, 4}, std::tuple{}};
  auto flattened = tuples::flatten(data);
  EXPECT_THAT(flattened, FieldsAre(1, 2, 3, 4));
}