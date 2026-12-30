#include "atb/logging/sink/null.h"
#include "gtest/gtest.h"
#include "test_error.hpp"

namespace atb {
namespace {

TEST(AtbLoggingNullSinkTest, FlushIsOptionalAndAlwaysSucceeds) {
  const auto sink = atb_LogSink_Null();
  ASSERT_TRUE(atb_LogSink_IsValid(&sink));
  EXPECT_EQ(nullptr, sink.ctx);
  EXPECT_EQ(nullptr, sink.flush);

  const atb_Error sentinel{123, -1};
  auto err = sentinel;
  EXPECT_TRUE(atb_LogSink_Flush(&sink, &err));
  EXPECT_EQ(sentinel, err);
  EXPECT_TRUE(atb_LogSink_FlushRaw(&sink, K_ATB_ERROR_IGNORED));
}

TEST(AtbLoggingNullSinkTest, DiscardsValidRecordsWithoutChangingError) {
  const auto sink = atb_LogSink_Null();
  const atb_StrView parts[] = {{"prefix", 6}, {"", 0}, {"a\0b", 3}};
  const atb_LogRecord records[] = {{nullptr, 0}, {parts, 3}};
  const atb_Error sentinel{123, -1};

  for (const auto &record : records) {
    SCOPED_TRACE(record.count);
    auto err = sentinel;
    EXPECT_TRUE(atb_LogSink_Write(&sink, &record, &err));
    EXPECT_EQ(sentinel, err);
    EXPECT_TRUE(atb_LogSink_WriteRaw(&sink, &record, K_ATB_ERROR_IGNORED));
  }
}

TEST(AtbLoggingNullSinkTest, CheckedWriteStillValidatesRecords) {
  const auto sink = atb_LogSink_Null();
  const atb_StrView part{nullptr, 1};
  const atb_LogRecord invalid{&part, 1};
  atb_Error err{};
  EXPECT_FALSE(atb_LogSink_Write(&sink, &invalid, &err));
  EXPECT_EQ(
      atb_Error_Make(K_ATB_ERROR_GENERIC, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT),
      err);
  EXPECT_FALSE(atb_LogSink_Write(&sink, nullptr, K_ATB_ERROR_IGNORED));
}

} // namespace
} // namespace atb
