#include "atb/logging/sink.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

TEST(AtbLoggingSinkTest, RequiresWriteCallback) {
  const atb_LogRecord record{};
  const atb_LogSink missing{
      nullptr,
      nullptr,
      [](void *) { return true; },
  };

  EXPECT_FALSE(atb_LogSink_IsValid(nullptr));
  EXPECT_FALSE(atb_LogSink_Write(nullptr, &record));
  EXPECT_FALSE(atb_LogSink_Flush(nullptr));
  EXPECT_FALSE(atb_LogSink_IsValid(&missing));
  EXPECT_FALSE(atb_LogSink_Write(&missing, &record));
  EXPECT_FALSE(atb_LogSink_Flush(&missing));
}

TEST(AtbLoggingSinkTest, AllowsStatelessSinkWithoutFlush) {
  const atb_LogSink sink{
      nullptr,
      [](void *ctx, const atb_LogRecord *) { return ctx == nullptr; },
      nullptr,
  };

  const atb_LogRecord record{};
  EXPECT_TRUE(atb_LogSink_IsValid(&sink));
  EXPECT_TRUE(atb_LogSink_Write(&sink, &record));
  EXPECT_TRUE(atb_LogSink_Flush(&sink));
  EXPECT_TRUE(atb_LogSink_FlushRaw(&sink));
}

TEST(AtbLoggingSinkTest, ValidatesAllPartsBeforeDispatch) {
  int calls = 0;
  const atb_LogSink sink{
      &calls,
      [](void *ctx, const atb_LogRecord *) {
        ++*static_cast<int *>(ctx);
        return true;
      },
      nullptr,
  };

  const atb_StrView parts[] = {{"first", 5}, {nullptr, 1}};
  const atb_LogRecord invalid{parts, 2};
  EXPECT_FALSE(atb_LogSink_Write(&sink, nullptr));
  EXPECT_FALSE(atb_LogSink_Write(&sink, &invalid));
  EXPECT_EQ(0, calls);
}

TEST(AtbLoggingSinkTest, ForwardsRecordAndCallbackResults) {
  struct State {
    const atb_LogRecord *expected;
    bool succeed;
    int writes;
    int flushes;
  };
  const atb_LogRecord record{};
  State state{&record, false, 0, 0};

  const atb_LogSink sink{
      &state,
      [](void *ctx, const atb_LogRecord *input) {
        auto &s = *static_cast<State *>(ctx);
        EXPECT_EQ(s.expected, input);
        ++s.writes;
        return s.succeed;
      },
      [](void *ctx) {
        auto &s = *static_cast<State *>(ctx);
        ++s.flushes;
        return s.succeed;
      },
  };

  for (bool success : {false, true}) {
    SCOPED_TRACE(success);
    state.succeed = success;
    EXPECT_EQ(success, atb_LogSink_Write(&sink, &record));
    EXPECT_EQ(success, atb_LogSink_WriteRaw(&sink, &record));
    EXPECT_EQ(success, atb_LogSink_Flush(&sink));
    EXPECT_EQ(success, atb_LogSink_FlushRaw(&sink));
  }
  EXPECT_EQ(4, state.writes);
  EXPECT_EQ(4, state.flushes);
}

} // namespace
} // namespace atb
