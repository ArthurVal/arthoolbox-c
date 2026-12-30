#include "test_error.hpp"

#include <array>

#include "atb/error/errno.h"
#include "atb/error/generic.h"
#include "atb/error/serialize.h"
#include "utils/format.hpp"
#include "utils/matchers.hpp"
#include "utils/random.hpp"

namespace atb {
namespace {

TEST(AtbErrorTest, Ignored) {
  EXPECT_PRED1(atb_Error_IsIgnored, K_ATB_ERROR_IGNORED);

  atb_Error err;
  EXPECT_NPRED1(atb_Error_IsIgnored, &err);
}

TEST(AtbErrorTest, Set) {
  // An ignored output is safe.
  atb_Error_Set(K_ATB_ERROR_IGNORED, 0, 0);

  atb_Error err;
  err.category = 0;
  err.code = 0;

  atb_Error_Set(&err, UINT32_MAX, -1);
  EXPECT_EQ(err.category, UINT32_MAX);
  EXPECT_EQ(err.code, -1);

  atb_RawError_Set(&err, -2);
  EXPECT_EQ(err.category, K_ATB_ERROR_RAW);
  EXPECT_EQ(err.code, -2);

  atb_GenericError_Set(&err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
  EXPECT_EQ(err.category, K_ATB_ERROR_GENERIC);
  EXPECT_EQ(err.code, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
}

TEST(AtbErrorTest, NativeCodes) {
  atb_Error err{};
  for (int code : {EDOM, 0, -42, 123456}) {
    SCOPED_TRACE(code);
    atb_Error_SetErrno(&err, code);
    EXPECT_EQ(K_ATB_ERROR_ERRNO, err.category);
    EXPECT_EQ(code, err.code);
  }
  atb_Error_SetErrno(K_ATB_ERROR_IGNORED, EDOM);
}

TEST(AtbErrorTest, ConstructionAndExactEquality) {
  static const atb_Error expected = atb_Error_INIT(UINT32_MAX, INT32_MIN);
  const auto err = atb_Error_Make(UINT32_MAX, INT32_MIN);
  EXPECT_EQ(expected, err);
  EXPECT_TRUE(atb_Error_Is(err, UINT32_MAX, INT32_MIN));
  EXPECT_TRUE(atb_Error_Eq(err, expected));
  EXPECT_FALSE(atb_Error_Eq(err, atb_Error_Make(0, INT32_MIN)));
  EXPECT_FALSE(atb_Error_Is(err, UINT32_MAX, 0));
}

TEST(AtbErrorTest, DiagnosticFormat) {
  const auto err = atb_Error_Make(0xABCD, INT32_MIN);
  EXPECT_EQ("{.category=0x0000ABCD, .code=-2147483648}",
            utils::MakeStringFromFmt(K_ATB_FMT_ERROR, ATB_FMT_VA_ARG_ERROR(err)));
}

TEST(AtbErrorTest, PackedValues) {
  EXPECT_EQ(UINT64_C(0x0000002AFFFFFFFF),
            atb_Error_ToU64(atb_Error_Make(42, -1)));
  EXPECT_EQ(atb_Error_Make(UINT32_MAX, INT32_MIN),
            atb_Error_FromU64(UINT64_C(0xFFFFFFFF80000000)));
  EXPECT_EQ(atb_Error_Make(0, INT32_MAX), atb_Error_FromU64(INT32_MAX));
  EXPECT_EQ(atb_Error_Make(0, 0), atb_Error_FromU64(0));
}

TEST(AtbErrorTest, PackedRoundTrip) {
  utils::Random rng;
  for (int i = 0; i < 512; ++i) {
    const auto value = rng.UniformInt<uint64_t>(0, UINT64_MAX);
    SCOPED_TRACE(value);
    EXPECT_EQ(value, atb_Error_ToU64(atb_Error_FromU64(value)));
  }
}

TEST(AtbErrorTest, BigEndianBytes) {
  const auto err = atb_Error_Make(0x01234567, -2);
  const std::array<uint8_t, 9> expected{
      0x01, 0x23, 0x45, 0x67, 0xff, 0xff, 0xff, 0xfe, 0xaa};
  std::array<uint8_t, 9> bytes{};
  bytes.back() = 0xaa;
  ASSERT_TRUE(atb_Error_Serialize(err, bytes.data(), bytes.size()));
  EXPECT_EQ(expected, bytes);
  atb_Error decoded{};
  ASSERT_TRUE(atb_Error_Deserialize(bytes.data(), bytes.size(), &decoded));
  EXPECT_EQ(err, decoded);
}

TEST(AtbErrorTest, InvalidBinaryBuffersLeaveOutputsUntouched) {
  std::array<uint8_t, K_ATB_ERROR_SERIALIZED_SIZE> bytes{};
  const auto before = bytes;
  auto err = atb_Error_Make(1, -1);
  EXPECT_FALSE(atb_Error_Serialize(err, nullptr, bytes.size()));
  EXPECT_FALSE(atb_Error_Deserialize(nullptr, bytes.size(), &err));
  EXPECT_FALSE(atb_Error_Deserialize(bytes.data(), bytes.size(), nullptr));
  for (size_t n = 0; n < bytes.size(); ++n) {
    SCOPED_TRACE(n);
    EXPECT_FALSE(atb_Error_Serialize(err, bytes.data(), n));
    EXPECT_EQ(before, bytes);
    EXPECT_FALSE(atb_Error_Deserialize(bytes.data(), n, &err));
    EXPECT_EQ(atb_Error_Make(1, -1), err);
  }
  ASSERT_TRUE(atb_Error_Serialize(err, bytes.data(), bytes.size()));
  atb_Error result{};
  ASSERT_TRUE(atb_Error_Deserialize(bytes.data(), bytes.size(), &result));
  EXPECT_EQ(err, result);
}

TEST(AtbErrorTest, FourCharacterCategory) {
  constexpr auto curl = ATB_ERROR_CATEGORY('C', 'U', 'R', 'L');
  static_assert(curl == UINT32_C(0x4355524C));
  static_assert(ATB_ERROR_CATEGORY(0xFF, 0x80, 0, 1) == UINT32_C(0xFF800001));
  EXPECT_EQ(UINT64_C(0x4355524C00000007),
            atb_Error_ToU64(atb_Error_Make(curl, 7)));
}

TEST(AtbErrorTest, GenericErrorNames) {
  EXPECT_STREQ("SUCCESS", atb_GenericError_ToString(K_ATB_ERROR_GENERIC_SUCCESS));
  const auto err = atb_Error_Make(K_ATB_ERROR_GENERIC, 1);
  EXPECT_STREQ("INVALID_ARGUMENT", atb_GenericError_ToString(err.code));
  EXPECT_STREQ("NO_MESSAGE_AVAILABLE",
               atb_GenericError_ToString(K_ATB_ERROR_GENERIC_NO_MSG_AVAILABLE));
  EXPECT_STREQ("STREAM_TIMEOUT", atb_GenericError_ToString(78));
  EXPECT_EQ(nullptr, atb_GenericError_ToString(-1));
  EXPECT_EQ(nullptr, atb_GenericError_ToString(INT32_MAX));
}

TEST(AtbErrorTest, NativeAndPortableDomainsAreDistinct) {
  atb_Error generic{};
  atb_GenericError_Set(&generic, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
  EXPECT_EQ(UINT64_C(0x0000000100000001), atb_Error_ToU64(generic));

  atb_Error native{};
  atb_Error_SetErrno(&native, generic.code);
  EXPECT_EQ(generic.code, native.code);
  EXPECT_NE(generic.category, native.category);
  EXPECT_FALSE(atb_Error_Eq(generic, native));

  atb_Error_SetErrno(&native, EDOM);
  EXPECT_TRUE(atb_Error_Is(native, K_ATB_ERROR_ERRNO, EDOM));
}

} // namespace

} // namespace atb

auto operator<<(std::ostream &os, const atb_Error &err) -> std::ostream & {
  os << "atb_Error"
     << utils::MakeStringFromFmt(K_ATB_FMT_ERROR, ATB_FMT_VA_ARG_ERROR(err));
  return os;
}

auto operator<<(std::ostream &os,
                const atb_Error *const err) -> std::ostream & {
  return utils::StreamPtrTo(os, err);
}

auto operator==(atb_Error lhs, atb_Error rhs) -> bool {
  return (lhs.category == rhs.category) && (lhs.code == rhs.code);
}
