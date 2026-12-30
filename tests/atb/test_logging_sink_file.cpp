#include <cstdio>
#include <memory>
#include <string>

#include "atb/error/errno.h"
#include "atb/logging/sink/file.h"
#include "gtest/gtest.h"
#include "test_error.hpp"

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
  EXPECT_FALSE(atb_LogSink_Flush(&sink, K_ATB_ERROR_IGNORED));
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

  const atb_Error sentinel{123, -1};
  auto err = sentinel;
  errno = EDOM;
  const bool ok = atb_LogSink_Write(&sink, &record, &err) &&
                  atb_LogSink_Write(&sink, &empty, &err) &&
                  atb_LogSink_Write(&sink, &record, K_ATB_ERROR_IGNORED) &&
                  atb_LogSink_Flush(&sink, &err);
  EXPECT_EQ(EDOM, errno);
  ASSERT_TRUE(ok);
  EXPECT_EQ(sentinel, err);

  ASSERT_EQ(0, std::fseek(file.get(), 0, SEEK_SET));
  char buffer[32];

  const auto n = std::fread(buffer, 1, sizeof(buffer), file.get());
  EXPECT_EQ(0, std::ferror(file.get()));
  EXPECT_EQ(std::string("[I]a\0b[I]a\0b", 12), std::string(buffer, n));
}

#if defined(__linux__)
TEST(AtbLoggingFileSinkTest, ReportsNativeWriteError) {
  std::unique_ptr<FILE, int (*)(FILE *)> file(std::fopen("/dev/full", "wb"),
                                              &std::fclose);
  if (!file) GTEST_SKIP() << "/dev/full unavailable";
  ASSERT_EQ(0, std::setvbuf(file.get(), nullptr, _IONBF, 0));
  const auto sink = atb_LogSink_File(file.get());
  const atb_StrView part{"x", 1};
  const atb_LogRecord record{&part, 1};
  atb_Error err{};
  errno = EDOM;
  const bool ok = atb_LogSink_Write(&sink, &record, &err);
  EXPECT_EQ(EDOM, errno);
  EXPECT_FALSE(ok);
  EXPECT_EQ(atb_Error_Make(K_ATB_ERROR_ERRNO, ENOSPC), err);
  EXPECT_FALSE(atb_LogSink_Write(&sink, &record, K_ATB_ERROR_IGNORED));
}

TEST(AtbLoggingFileSinkTest, ReportsDeferredFlushError) {
  char buffer[BUFSIZ];
  std::unique_ptr<FILE, int (*)(FILE *)> file(std::fopen("/dev/full", "wb"),
                                              &std::fclose);
  if (!file) GTEST_SKIP() << "/dev/full unavailable";
  ASSERT_EQ(0, std::setvbuf(file.get(), buffer, _IOFBF, sizeof(buffer)));
  const auto sink = atb_LogSink_File(file.get());
  const atb_StrView part{"x", 1};
  const atb_LogRecord record{&part, 1};
  atb_Error err{};
  ASSERT_TRUE(atb_LogSink_Write(&sink, &record, &err));
  errno = EDOM;
  const bool ok = atb_LogSink_Flush(&sink, &err);
  EXPECT_EQ(EDOM, errno);
  EXPECT_FALSE(ok);
  EXPECT_EQ(atb_Error_Make(K_ATB_ERROR_ERRNO, ENOSPC), err);
}
#endif

} // namespace
} // namespace atb
