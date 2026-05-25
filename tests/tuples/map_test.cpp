import dwhipp.cpp_utils.tuples;

using namespace dwhipp::cpp_utils;

#include <tuple>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using testing::FieldsAre;

TEST(MapTest, Simple) {
  std::tuple data = {1, 2, 3, 4};
  auto doubled = [](int v) { return v * 2; };
  EXPECT_THAT(tuples::map(doubled, data), FieldsAre(2, 4, 6, 8));
}
