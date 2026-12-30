#include "atb/logging/event.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

TEST(AtbLoggingLocationTest, CapturesCallSite) {
  const int line = __LINE__ + 1;
  const atb_LogLocation location = atb_LogLocation_INIT;
  EXPECT_TRUE(atb_LogLocation_IsValid(&location));
  EXPECT_STREQ(__FILE__, location.file);
  EXPECT_STREQ(__func__, location.func);
  EXPECT_EQ(line, location.line);
}

TEST(AtbLoggingLocationTest, RejectsMissingFieldsAndNonpositiveLines) {
  EXPECT_FALSE(atb_LogLocation_IsValid(nullptr));
  const atb_LogLocation invalid[] = {{nullptr, "fn", 1},
                                     {"file.c", nullptr, 1},
                                     {"file.c", "fn", 0},
                                     {"file.c", "fn", -1}};
  for (const auto &location : invalid) {
    EXPECT_FALSE(atb_LogLocation_IsValid(&location));
  }
}

TEST(AtbLoggingEventTest, LocationIsOptionalAtEveryLevel) {
  const atb_LogLocation location = atb_LogLocation_INIT;
  for (auto lvl : {K_ATB_LOG_TRACE, K_ATB_LOG_DEBUG, K_ATB_LOG_INFO,
                   K_ATB_LOG_WARNING, K_ATB_LOG_ERROR, K_ATB_LOG_FATAL}) {
    SCOPED_TRACE(static_cast<int>(lvl));
    atb_LogEvent event{lvl, {0, 0}, {"", 0}, nullptr};
    EXPECT_TRUE(atb_LogEvent_IsValid(&event));
    event.location = &location;
    EXPECT_TRUE(atb_LogEvent_IsValid(&event));
  }
}

TEST(AtbLoggingEventTest, RejectsInvalidFields) {
  EXPECT_FALSE(atb_LogEvent_IsValid(nullptr));
  const atb_LogLocation invalid{"file.c", "fn", 0};
  atb_LogEvent event{K_ATB_LOG_INFO, {42, 0}, {"hello", 5}, &invalid};
  EXPECT_FALSE(atb_LogEvent_IsValid(&event));
  event.location = nullptr;
  ASSERT_TRUE(atb_LogEvent_IsValid(&event));
  event.lvl = static_cast<ATB_LOG_LVL>(15);
  EXPECT_FALSE(atb_LogEvent_IsValid(&event));
  event.lvl = K_ATB_LOG_INFO;
  event.msg = {nullptr, 1};
  EXPECT_FALSE(atb_LogEvent_IsValid(&event));
}

TEST(AtbLoggingEventTest, RequiresNormalizedNanoseconds) {
  atb_LogEvent event{K_ATB_LOG_TRACE, {0, 999999999L}, {"body", 4}, nullptr};
  EXPECT_TRUE(atb_LogEvent_IsValid(&event));
  event.stamp.tv_nsec = 1000000000L;
  EXPECT_FALSE(atb_LogEvent_IsValid(&event));
  event.stamp.tv_nsec = -1;
  EXPECT_FALSE(atb_LogEvent_IsValid(&event));
}

} // namespace
} // namespace atb
