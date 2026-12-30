#include "atb/logging/record.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

TEST(AtbLoggingRecordTest, RejectsNullRecord) {
  size_t size = 42;
  EXPECT_FALSE(atb_LogRecord_IsValid(nullptr));
  EXPECT_FALSE(atb_LogRecord_GetSize(nullptr, &size, K_ATB_ERROR_IGNORED));
  EXPECT_EQ(42u, size);
}

TEST(AtbLoggingRecordTest, RejectsMissingArrayForNonzeroCount) {
  const atb_LogRecord record{nullptr, 1};
  size_t size = 42;
  EXPECT_FALSE(atb_LogRecord_IsValid(&record));
  EXPECT_FALSE(atb_LogRecord_GetSize(&record, &size, K_ATB_ERROR_IGNORED));
  EXPECT_EQ(42u, size);
}

TEST(AtbLoggingRecordTest, EmptyRecord) {
  const atb_StrView unused{nullptr, 1};
  const atb_LogRecord records[] = {{nullptr, 0}, {&unused, 0}};
  for (const auto &record : records) {
    SCOPED_TRACE(testing::Message() << "parts = " << record.parts);
    size_t size = 42;
    EXPECT_TRUE(atb_LogRecord_IsValid(&record));
    ASSERT_TRUE(atb_LogRecord_GetSize(&record, &size, K_ATB_ERROR_IGNORED));
    EXPECT_EQ(0u, size);
    EXPECT_FALSE(atb_LogRecord_GetSize(&record, nullptr, K_ATB_ERROR_IGNORED));
  }
}

TEST(AtbLoggingRecordTest, CountsBytesAcrossFragments) {
  const char body[] = {'a', '\0', 'b'};
  const atb_StrView parts[] = {
      {"[INFO] ", 7}, {"", 0}, {body, sizeof(body)}, {"\n", 1}};
  const atb_LogRecord record{parts, 4};
  size_t size = 0;
  EXPECT_TRUE(atb_LogRecord_IsValid(&record));
  ASSERT_TRUE(atb_LogRecord_GetSize(&record, &size, K_ATB_ERROR_IGNORED));
  EXPECT_EQ(11u, size);
}

TEST(AtbLoggingRecordTest, RejectsInvalidViews) {
  for (size_t length : {0u, 1u}) {
    SCOPED_TRACE(testing::Message() << "invalid view length = " << length);
    const atb_StrView parts[] = {{"first", 5}, {nullptr, length}};
    const atb_LogRecord record{parts, 2};
    size_t size = 42;
    EXPECT_FALSE(atb_LogRecord_IsValid(&record));
    EXPECT_FALSE(atb_LogRecord_GetSize(&record, &size, K_ATB_ERROR_IGNORED));
    EXPECT_EQ(42u, size);
  }
}

TEST(AtbLoggingRecordTest, DetectsByteCountOverflow) {
  // Synthetic lengths exercise only the descriptors. No bytes are read.
  atb_StrView parts[] = {{"x", SIZE_MAX - 1}, {"yz", 1}};
  const atb_LogRecord record{parts, 2};
  size_t size = 0;
  ASSERT_TRUE(atb_LogRecord_GetSize(&record, &size, K_ATB_ERROR_IGNORED));
  EXPECT_EQ(SIZE_MAX, size);
  EXPECT_TRUE(atb_LogRecord_IsValid(&record));
  atb_Error err{};
  parts[1].size = 2;
  EXPECT_FALSE(atb_LogRecord_IsValid(&record));
  EXPECT_FALSE(atb_LogRecord_GetSize(&record, &size, &err));
  EXPECT_TRUE(atb_Error_Is(err, K_ATB_ERROR_GENERIC,
                           K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE));
  EXPECT_EQ(SIZE_MAX, size);
}

} // namespace
} // namespace atb
