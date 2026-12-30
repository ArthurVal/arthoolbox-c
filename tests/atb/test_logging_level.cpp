#include "test_logging_level.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <random>

#include "gtest/gtest.h"

auto operator<<(std::ostream &os, ATB_LOG_LVL lvl) -> std::ostream & {
  const char *name = atb_LogLvl_ToString(lvl);
  return os << static_cast<int>(lvl) << " (" << (name ? name : "UNKNOWN")
            << ")";
}

namespace atb {
namespace {

constexpr struct {
  ATB_LOG_LVL lvl;
  int value;
  const char *name;
} levels[] = {
    {K_ATB_LOG_TRACE, 10, "TRACE"}, {K_ATB_LOG_DEBUG, 20, "DEBUG"},
    {K_ATB_LOG_INFO, 30, "INFO"},   {K_ATB_LOG_WARNING, 40, "WARNING"},
    {K_ATB_LOG_ERROR, 50, "ERROR"}, {K_ATB_LOG_FATAL, 60, "FATAL"},
};

TEST(AtbLoggingLevelTest, ValidLevels) {
  for (const auto &level : levels) {
    SCOPED_TRACE(level.name);
    EXPECT_EQ(level.value, static_cast<int>(level.lvl));
    EXPECT_STREQ(level.name, atb_LogLvl_ToString(level.lvl));
    EXPECT_TRUE(atb_LogLvl_IsValid(level.lvl));
  }
}

void ExpectInvalidLevel(int value) {
  SCOPED_TRACE(value);
  const auto lvl = static_cast<ATB_LOG_LVL>(value);
  EXPECT_EQ(nullptr, atb_LogLvl_ToString(lvl));
  EXPECT_FALSE(atb_LogLvl_IsValid(lvl));
}

TEST(AtbLoggingLevelTest, InvalidLevels) {
  for (int value : {0, 9, 11, 15, 25, 35, 45, 55, 59, 61, 63}) {
    ExpectInvalidLevel(value);
  }
}

TEST(AtbLoggingLevelTest, RandomInvalidLevels) {
  const int seed = testing::UnitTest::GetInstance()->random_seed();
  std::cout << "GoogleTest seed = " << seed << std::endl;
  SCOPED_TRACE(testing::Message() << "--gtest_random_seed=" << seed);
  std::mt19937 rng(seed);

  // The C++ range of this unfixed enum is 0..63 (largest enumerator is 60).
  // Casting arbitrary integers outside that range would be undefined.
  for (int sample = 0; sample < 256; ++sample) {
    const int value = static_cast<int>(rng() & 63u);
    if (std::none_of(
            std::begin(levels), std::end(levels),
            [value](const auto &level) { return level.value == value; })) {
      ExpectInvalidLevel(value);
    }
  }
}

TEST(AtbLoggingLevelTest, FromString) {
  for (const auto &level : levels) {
    SCOPED_TRACE(level.name);
    ATB_LOG_LVL parsed{};
    ASSERT_TRUE(atb_LogLvl_FromString(
        atb_StrView_From_NullTerminated(level.name), &parsed));
    EXPECT_EQ(level.lvl, parsed);
  }
}

TEST(AtbLoggingLevelTest, FromStringUsesViewLength) {
  ATB_LOG_LVL parsed{};
  ASSERT_TRUE(atb_LogLvl_FromString(atb_StrView_From("INFO!", 4), &parsed));
  EXPECT_EQ(K_ATB_LOG_INFO, parsed);

  EXPECT_FALSE(atb_LogLvl_FromString(atb_StrView_From("DEBUG\0!", 7), &parsed));
  EXPECT_EQ(K_ATB_LOG_INFO, parsed);
}

TEST(AtbLoggingLevelTest, FromStringRejectsInvalidNames) {
  for (const char *name : {"", "INF", "INFO!", "info", "Info", " INFO", "INFO ",
                           "WARN", "30", "UNKNOWN"}) {
    SCOPED_TRACE(name);
    auto parsed = K_ATB_LOG_FATAL;
    EXPECT_FALSE(
        atb_LogLvl_FromString(atb_StrView_From_NullTerminated(name), &parsed));
    EXPECT_EQ(K_ATB_LOG_FATAL, parsed);
  }
}

} // namespace
} // namespace atb
