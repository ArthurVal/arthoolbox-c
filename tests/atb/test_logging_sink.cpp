#include "atb/logging/sink.h"
#include "test_error.hpp"

namespace atb {
namespace {

TEST(AtbLoggingSinkTest, RequiresWriteCallback) {
  const atb_LogRecord record{};
  const atb_LogSink missing{
      nullptr,
      nullptr,
      [](void *, atb_Error *) { return true; },
  };

  const atb_Error invalid{K_ATB_ERROR_GENERIC,
                          K_ATB_ERROR_GENERIC_INVALID_ARGUMENT};
  const atb_LogSink *cases[] = {nullptr, &missing};
  for (auto sink : cases) {
    SCOPED_TRACE(testing::Message() << "sink = " << sink);
    atb_Error err{};
    EXPECT_FALSE(atb_LogSink_IsValid(sink));
    EXPECT_FALSE(atb_LogSink_Write(sink, &record, &err));
    EXPECT_EQ(invalid, err);
    err = {};
    EXPECT_FALSE(atb_LogSink_Flush(sink, &err));
    EXPECT_EQ(invalid, err);
  }
}

TEST(AtbLoggingSinkTest, AllowsStatelessSinkWithoutFlush) {
  const atb_LogSink sink{
      nullptr,
      [](void *ctx, const atb_LogRecord *, atb_Error *) {
        return ctx == nullptr;
      },
      nullptr,
  };

  const atb_LogRecord record{};
  const atb_Error sentinel{123, -1};
  auto err = sentinel;
  EXPECT_TRUE(atb_LogSink_IsValid(&sink));
  EXPECT_TRUE(atb_LogSink_Write(&sink, &record, &err));
  EXPECT_TRUE(atb_LogSink_Flush(&sink, &err));
  EXPECT_TRUE(atb_LogSink_FlushRaw(&sink, &err));
  EXPECT_EQ(sentinel, err);
}

TEST(AtbLoggingSinkTest, ValidatesAllPartsBeforeDispatch) {
  int calls = 0;
  const atb_LogSink sink{
      &calls,
      [](void *ctx, const atb_LogRecord *, atb_Error *) {
        ++*static_cast<int *>(ctx);
        return true;
      },
      nullptr,
  };

  const atb_LogRecord missing{nullptr, 1};
  const atb_StrView parts[] = {{"first", 5}, {nullptr, 1}};
  const atb_LogRecord invalid{parts, 2};
  const atb_StrView huge[] = {{"x", SIZE_MAX}, {"y", 1}};
  const atb_LogRecord overflow{huge, 2};

  const struct {
    const char *name;
    const atb_LogRecord *record;
    ATB_ERROR_GENERIC code;
  } cases[] = {
      {"null record", nullptr, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT},
      {"missing parts", &missing, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT},
      {"invalid view", &invalid, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT},
      {"size overflow", &overflow, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE},
  };

  for (const auto &item : cases) {
    SCOPED_TRACE(item.name);
    atb_Error err{123, -1};
    EXPECT_FALSE(atb_LogSink_Write(&sink, item.record, &err));
    EXPECT_EQ(atb_Error_Make(K_ATB_ERROR_GENERIC, item.code), err);
    EXPECT_FALSE(atb_LogSink_Write(&sink, item.record, K_ATB_ERROR_IGNORED));
    EXPECT_EQ(0, calls);
  }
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
      [](void *ctx, const atb_LogRecord *input, atb_Error *err) {
        auto &s = *static_cast<State *>(ctx);
        EXPECT_EQ(s.expected, input);
        ++s.writes;
        if (!s.succeed) atb_Error_Set(err, 123, -1);
        return s.succeed;
      },
      [](void *ctx, atb_Error *err) {
        auto &s = *static_cast<State *>(ctx);
        ++s.flushes;
        if (!s.succeed) atb_Error_Set(err, 123, -2);
        return s.succeed;
      },
  };

  atb_Error err{};
  EXPECT_FALSE(atb_LogSink_Write(&sink, &record, &err) &&
               atb_LogSink_Flush(&sink, &err));
  EXPECT_EQ(0, state.flushes);
  EXPECT_EQ(atb_Error_Make(123, -1), err);
  EXPECT_FALSE(atb_LogSink_Flush(&sink, &err));
  EXPECT_EQ(atb_Error_Make(123, -2), err);
  EXPECT_FALSE(atb_LogSink_WriteRaw(&sink, &record, &err));
  EXPECT_EQ(atb_Error_Make(123, -1), err);
  EXPECT_FALSE(atb_LogSink_FlushRaw(&sink, &err));
  EXPECT_EQ(atb_Error_Make(123, -2), err);
  EXPECT_FALSE(atb_LogSink_Write(&sink, &record, K_ATB_ERROR_IGNORED));
  EXPECT_FALSE(atb_LogSink_Flush(&sink, K_ATB_ERROR_IGNORED));

  state.succeed = true;
  EXPECT_TRUE(atb_LogSink_Write(&sink, &record, &err) &&
              atb_LogSink_Flush(&sink, &err));
  EXPECT_EQ(atb_Error_Make(123, -2), err);
  EXPECT_EQ(4, state.writes);
  EXPECT_EQ(4, state.flushes);
}

} // namespace
} // namespace atb
