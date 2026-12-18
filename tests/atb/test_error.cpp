#include "test_error.hpp"

#include <cerrno>
#include <cstdio>

namespace atb {
namespace {

TEST(AtbErrorTest, Ignored) {
  EXPECT_PRED1(atb_Error_IsIgnored, K_ATB_ERROR_IGNORED);

  atb_Error err;
  EXPECT_NPRED1(atb_Error_IsIgnored, &err);
}

TEST(AtbErrorTest, Set) {
  // No crashs
  atb_Error_Set(K_ATB_ERROR_IGNORED, 0, 0);

  atb_Error err;
  err.category = 0;
  err.code = 0;

  atb_Error_Set(&err, 123, -1);
  EXPECT_EQ(err.category, 123);
  EXPECT_EQ(err.code, -1);

  atb_RawError_Set(&err, -2);
  EXPECT_EQ(err.category, K_ATB_ERROR_RAW);
  EXPECT_EQ(err.code, -2);

  atb_GenericError_Set(&err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
  EXPECT_EQ(err.category, K_ATB_ERROR_GENERIC);
  EXPECT_EQ(err.code, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
}

TEST(AtbErrorTest, GenericErrnoMapping) {
  int errno_value = -1;
  ATB_ERROR_GENERIC code = K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE;

  // SUCCESS maps to/from 0
  EXPECT_TRUE(
      atb_GenericError_ToErrno(K_ATB_ERROR_GENERIC_SUCCESS, &errno_value));
  EXPECT_EQ(errno_value, 0);
  EXPECT_TRUE(atb_GenericError_FromErrno(0, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_SUCCESS);

  // Common codes round-trip through errno (each of these errno values has a
  // single GENERIC counterpart on every platform)
  for (auto c :
       {K_ATB_ERROR_GENERIC_INVALID_ARGUMENT,
        K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN,
        K_ATB_ERROR_GENERIC_NOT_ENOUGH_MEMORY,
        K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE, K_ATB_ERROR_GENERIC_INTERRUPTED}) {
    ASSERT_TRUE(atb_GenericError_ToErrno(c, &errno_value));
    ATB_ERROR_GENERIC back = K_ATB_ERROR_GENERIC_SUCCESS;
    ASSERT_TRUE(atb_GenericError_FromErrno(errno_value, &back));
    EXPECT_EQ(back, c);
  }

  // The enum values are platform-independent: no duplicates
  EXPECT_NE(K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK,
            K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN);
  EXPECT_NE(K_ATB_ERROR_GENERIC_NOT_SUPPORTED,
            K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED);
  EXPECT_NE(K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR,
            K_ATB_ERROR_GENERIC_OWNER_DEAD);

  // Unknown errno value: fails and leaves dest unchanged
  code = K_ATB_ERROR_GENERIC_SUCCESS;
  EXPECT_FALSE(atb_GenericError_FromErrno(-1, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_SUCCESS);
}

TEST(AtbErrorTest, GenericErrnoMappingAliases) {
  int errno_value = -1;
  ATB_ERROR_GENERIC code = K_ATB_ERROR_GENERIC_SUCCESS;

#if defined(EAGAIN)
  // EAGAIN always maps to TRY_AGAIN, even where EWOULDBLOCK == EAGAIN
  ASSERT_TRUE(atb_GenericError_FromErrno(EAGAIN, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN);

  ASSERT_TRUE(atb_GenericError_ToErrno(
      K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN, &errno_value));
  EXPECT_EQ(errno_value, EAGAIN);
#endif

#if defined(EWOULDBLOCK)
  ASSERT_TRUE(atb_GenericError_ToErrno(K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK,
                                       &errno_value));
  EXPECT_EQ(errno_value, EWOULDBLOCK);

  ASSERT_TRUE(atb_GenericError_FromErrno(EWOULDBLOCK, &code));
#if defined(EAGAIN) && (EWOULDBLOCK == EAGAIN)
  // Aliased: the more common POSIX name (EAGAIN) wins
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN);
#else
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK);
#endif
#endif

#if defined(ENOTSUP)
  ASSERT_TRUE(atb_GenericError_FromErrno(ENOTSUP, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_NOT_SUPPORTED);

  ASSERT_TRUE(
      atb_GenericError_ToErrno(K_ATB_ERROR_GENERIC_NOT_SUPPORTED, &errno_value));
  EXPECT_EQ(errno_value, ENOTSUP);
#endif

#if defined(EOPNOTSUPP)
  ASSERT_TRUE(atb_GenericError_ToErrno(
      K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED, &errno_value));
  EXPECT_EQ(errno_value, EOPNOTSUPP);

  ASSERT_TRUE(atb_GenericError_FromErrno(EOPNOTSUPP, &code));
#if defined(ENOTSUP) && (EOPNOTSUPP == ENOTSUP)
  // Aliased: the more common POSIX name (ENOTSUP) wins
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_NOT_SUPPORTED);
#else
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED);
#endif
#endif

#if defined(EDEADLK)
  ASSERT_TRUE(atb_GenericError_FromErrno(EDEADLK, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR);
#if defined(EDEADLOCK) && (EDEADLOCK == EDEADLK)
  ASSERT_TRUE(atb_GenericError_FromErrno(EDEADLOCK, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR);
#endif
#endif

#if defined(ENODATA)
  // Never the DEPRECATED NO_MSG_AVAILABLE
  ASSERT_TRUE(atb_GenericError_FromErrno(ENODATA, &code));
  EXPECT_EQ(code, K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE);
#endif
}

TEST(AtbErrorDeathTest, GenericErrnoMapping) {
  EXPECT_DEBUG_DEATH(
      atb_GenericError_ToErrno(K_ATB_ERROR_GENERIC_SUCCESS, nullptr),
      "dest != NULL");
  EXPECT_DEBUG_DEATH(atb_GenericError_FromErrno(0, nullptr), "dest != NULL");
}

TEST(AtbErrorTest, Fmt) {
  char buf[64];
  atb_Error err;

  err.category = 0x1A;
  err.code = 42;
  ASSERT_GT(snprintf(buf, sizeof(buf), K_ATB_FMT_ERROR,
                     ATB_FMT_VA_ARG_ERROR(err)),
            0);
  EXPECT_STREQ(buf, "{.category=0X1A, .code=42}");

  err.category = 0xFF;
  err.code = -123;
  ASSERT_GT(snprintf(buf, sizeof(buf), K_ATB_FMT_ERROR,
                     ATB_FMT_VA_ARG_ERROR(err)),
            0);
  EXPECT_STREQ(buf, "{.category=0XFF, .code=-123}");

  err.category = 0x01;
  err.code = INT32_MIN;
  ASSERT_GT(snprintf(buf, sizeof(buf), K_ATB_FMT_ERROR,
                     ATB_FMT_VA_ARG_ERROR(err)),
            0);
  EXPECT_STREQ(buf, "{.category=0X01, .code=-2147483648}");
}

} // namespace

} // namespace atb

auto operator<<(std::ostream &os, const atb_Error &err) -> std::ostream & {
  os << "atb_Error"
     << atb::MakeStringFromFmt(K_ATB_FMT_ERROR, ATB_FMT_VA_ARG_ERROR(err));
  return os;
}

auto operator<<(std::ostream &os, const atb_Error *const err)
    -> std::ostream & {
  return atb::StreamPtrTo(os, err);
}

auto operator==(atb_Error lhs, atb_Error rhs) -> bool {
  return (lhs.category == rhs.category) && (lhs.code == rhs.code);
}
