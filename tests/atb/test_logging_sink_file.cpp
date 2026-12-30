#include <cstdio>
#include <memory>
#include <string>

#include "atb/logging/sink/file.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

TEST(AtbLoggingFileSinkTest, DefaultUsesStandardError) {
  const auto sink = atb_LogSink_Default();
  ASSERT_TRUE(atb_LogSink_IsValid(&sink));
  EXPECT_EQ(stderr, sink.ctx);
  EXPECT_EQ(atb_LogSink_File(stderr).write, sink.write);
  EXPECT_EQ(atb_LogSink_File(stderr).flush, sink.flush);
}

TEST(AtbLoggingFileSinkTest, RejectsNullStream) {
  const auto sink = atb_LogSink_File(nullptr);
  EXPECT_FALSE(atb_LogSink_IsValid(&sink));
  EXPECT_FALSE(atb_LogSink_Flush(&sink));
}

TEST(AtbLoggingFileSinkTest, WritesOnlySuppliedBytesInOrder) {
  std::unique_ptr<FILE, int (*)(FILE *)> file(std::tmpfile(), &std::fclose);
  ASSERT_NE(nullptr, file);

  const auto sink = atb_LogSink_File(file.get());
  ASSERT_TRUE(atb_LogSink_IsValid(&sink));

  const char body[] = {'a', '\0', 'b'};
  const atb_StrView parts[] = {
      {"[I]ignored", 3},
      {"", 0},
      {body, sizeof(body)},
  };

  const atb_LogRecord record{parts, std::size(parts)};
  const atb_LogRecord empty{};

  ASSERT_TRUE(atb_LogSink_Write(&sink, &record));
  ASSERT_TRUE(atb_LogSink_Write(&sink, &empty));
  ASSERT_TRUE(atb_LogSink_Write(&sink, &record));
  ASSERT_TRUE(atb_LogSink_Flush(&sink));

  ASSERT_EQ(0, std::fseek(file.get(), 0, SEEK_SET));
  char buffer[32];

  const auto n = std::fread(buffer, 1, sizeof(buffer), file.get());
  EXPECT_EQ(0, std::ferror(file.get()));
  EXPECT_EQ(std::string("[I]a\0b[I]a\0b", 12), std::string(buffer, n));
}

} // namespace
} // namespace atb
