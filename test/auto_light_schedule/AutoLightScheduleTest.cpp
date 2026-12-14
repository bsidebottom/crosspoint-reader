#include "src/util/AutoLightSchedule.h"

#include <gtest/gtest.h>

TEST(AutoLightScheduleTest, UsesStartInclusiveEndExclusiveRange) {
  constexpr uint16_t start = 8 * 60;
  constexpr uint16_t end = 17 * 60;

  EXPECT_FALSE(auto_light::isInWindow(start - 1, start, end));
  EXPECT_TRUE(auto_light::isInWindow(start, start, end));
  EXPECT_TRUE(auto_light::isInWindow(end - 1, start, end));
  EXPECT_FALSE(auto_light::isInWindow(end, start, end));
}

TEST(AutoLightScheduleTest, HandlesWindowCrossingMidnight) {
  constexpr uint16_t start = 22 * 60;
  constexpr uint16_t end = 6 * 60;

  EXPECT_FALSE(auto_light::isInWindow(start - 1, start, end));
  EXPECT_TRUE(auto_light::isInWindow(start, start, end));
  EXPECT_TRUE(auto_light::isInWindow(23 * 60, start, end));
  EXPECT_TRUE(auto_light::isInWindow(0, start, end));
  EXPECT_TRUE(auto_light::isInWindow(end - 1, start, end));
  EXPECT_FALSE(auto_light::isInWindow(end, start, end));
}

TEST(AutoLightScheduleTest, RejectsEmptyOrInvalidRanges) {
  EXPECT_FALSE(auto_light::isInWindow(0, 0, 0));
  EXPECT_FALSE(auto_light::isInWindow(24 * 60, 0, 60));
  EXPECT_FALSE(auto_light::isInWindow(0, 24 * 60, 60));
  EXPECT_FALSE(auto_light::isInWindow(0, 60, 24 * 60));
}
