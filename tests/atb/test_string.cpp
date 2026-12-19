#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>

#include "atb/string.h"
#include "gtest/gtest.h"
#include "test_error.hpp"
#include "test_span_string.hpp"

using namespace std::string_view_literals;

namespace atb {
namespace {

/*****************************************************************************/
/*                                GetIntBase                                 */
/*****************************************************************************/

TEST(AtbStringDeathTest, GetIntBase) {
  ATB_INT_BASE base;
  EXPECT_DEBUG_DEATH(atb_String_GetIntBase(K_ATB_ANYSPAN_INVALID, &base,
                                           nullptr, K_ATB_ERROR_IGNORED),
                     "IsValid");

  EXPECT_DEBUG_DEATH(
      atb_String_GetIntBase(atb_StrView_From_StrLiteral("123"), nullptr,
                            nullptr, K_ATB_ERROR_IGNORED),
      "base != NULL");
}

TEST(AtbStringTest, GetIntBase) {
  atb_Error err;
  atb_StrView remaining = K_ATB_ANYSPAN_INVALID;
  ATB_INT_BASE base;

  // Decimal
  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_DEC);
  EXPECT_EQ(ToSv(remaining), "0"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("12378"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_DEC);
  EXPECT_EQ(ToSv(remaining), "12378"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("-12"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_DEC);
  EXPECT_EQ(ToSv(remaining), "-12"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("+42"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_DEC);
  EXPECT_EQ(ToSv(remaining), "+42"sv);

  // Hexadecimal
  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0x12378"),
                                    &base, &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_HEX);
  EXPECT_EQ(ToSv(remaining), "12378"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0XAF"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_HEX);
  EXPECT_EQ(ToSv(remaining), "AF"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("-0xFF"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_HEX);
  EXPECT_EQ(ToSv(remaining), "FF"sv);

  // Octal
  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0777"), &base,
                                    &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_OCT);
  EXPECT_EQ(ToSv(remaining), "777"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0o2135"),
                                    &base, &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_OCT);
  EXPECT_EQ(ToSv(remaining), "2135"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0O2135"),
                                    &base, &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_OCT);
  EXPECT_EQ(ToSv(remaining), "2135"sv);

  // Binary
  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0b10010"),
                                    &base, &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_BIN);
  EXPECT_EQ(ToSv(remaining), "10010"sv);

  EXPECT_TRUE(atb_String_GetIntBase(atb_StrView_From_StrLiteral("0B10010"),
                                    &base, &remaining, &err))
      << err;
  EXPECT_EQ(base, K_ATB_INT_BIN);
  EXPECT_EQ(ToSv(remaining), "10010"sv);

  // Failures
  EXPECT_FALSE(atb_String_GetIntBase(atb_StrView_From_StrLiteral(""), &base,
                                     &remaining, &err));
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_INVALID_ARGUMENT}));

  for (auto bad : {"A0B10010"sv, "-"sv, "+"sv, "-A"sv, "+x"sv,
                   "\xFF"
                   "1"sv}) {
    EXPECT_FALSE(atb_String_GetIntBase(atb_StrView_From(bad.data(), bad.size()),
                                       &base, &remaining, &err))
        << "Input: " << bad;
    EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                              K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN}));
  }
}

/*****************************************************************************/
/*                          IntWidth & FromInt                               */
/*****************************************************************************/

TEST(AtbStringDeathTest, IntWidthAndFromInt) {
  char str[50];
  const atb_StrSpan dest = atb_AnySpan_From_Array(str);

  EXPECT_DEBUG_DEATH(atb_String_IntWidth_u(123, 37), "IntBase_IsValid");
  EXPECT_DEBUG_DEATH(atb_String_IntWidth_u(123, 1), "IntBase_IsValid");
  EXPECT_DEBUG_DEATH(atb_String_IntWidth_i(-123, -1), "IntBase_IsValid");

  EXPECT_DEBUG_DEATH(
      atb_String_FromInt_u(123, K_ATB_INT_DEC, K_ATB_ANYSPAN_INVALID, nullptr,
                           K_ATB_ERROR_IGNORED),
      "IsValid");
  EXPECT_DEBUG_DEATH(
      atb_String_FromInt_i(-123, K_ATB_INT_DEC, K_ATB_ANYSPAN_INVALID, nullptr,
                           K_ATB_ERROR_IGNORED),
      "IsValid");

  EXPECT_DEBUG_DEATH(
      atb_String_FromInt_u(12345, 37, dest, nullptr, K_ATB_ERROR_IGNORED),
      "IntBase_IsValid");
  EXPECT_DEBUG_DEATH(
      atb_String_FromInt_u(12345, 1, dest, nullptr, K_ATB_ERROR_IGNORED),
      "IntBase_IsValid");
  EXPECT_DEBUG_DEATH(
      atb_String_FromInt_i(12345, -1, dest, nullptr, K_ATB_ERROR_IGNORED),
      "IntBase_IsValid");
}

TEST(AtbStringTest, IntWidth) {
  EXPECT_EQ(atb_String_IntWidth_u(0, K_ATB_INT_DEC), 1u);
  EXPECT_EQ(atb_String_IntWidth_u(12345, K_ATB_INT_DEC), 5u);
  EXPECT_EQ(atb_String_IntWidth_u(12345, K_ATB_INT_AUTO), 5u);
  EXPECT_EQ(atb_String_IntWidth_u(0xFF, K_ATB_INT_HEX), 2u);
  EXPECT_EQ(atb_String_IntWidth_u(0b111, K_ATB_INT_BIN), 3u);

  EXPECT_EQ(atb_String_IntWidth_i(0, K_ATB_INT_DEC), 1u);
  EXPECT_EQ(atb_String_IntWidth_i(-12345, K_ATB_INT_DEC), 6u);
  EXPECT_EQ(atb_String_IntWidth_i(std::numeric_limits<intmax_t>::min(),
                                  K_ATB_INT_DEC),
            std::to_string(std::numeric_limits<intmax_t>::min()).size());

  // Non-decimal negative numbers measure unsigned two's-complement width
  EXPECT_EQ(atb_String_IntWidth_i(-1, K_ATB_INT_HEX), sizeof(uintmax_t) * 2u);
}

TEST(AtbStringTest, FromInt) {
  char str[80];
  const atb_StrSpan dest = atb_AnySpan_From_Array(str);

  atb_Error err;
  atb_StrSpan remaining = K_ATB_ANYSPAN_INVALID;

  // Zero
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_u(0, K_ATB_INT_DEC, dest, &remaining, &err))
      << err;
  EXPECT_EQ(std::string_view(str), "0"sv);
  EXPECT_EQ(remaining.size, dest.size - 1u);

  // UNSIGNED - DEC & AUTO
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(
      atb_String_FromInt_u(12345, K_ATB_INT_AUTO, dest, &remaining, &err))
      << err;
  EXPECT_EQ(std::string_view(str), "12345"sv);
  EXPECT_EQ(remaining.data, std::next(dest.data, 5));
  EXPECT_EQ(remaining.size, dest.size - 5u);

  // SIGNED - DEC & INTMAX_MIN / INTMAX_MAX
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_i(-20, K_ATB_INT_DEC, dest, &remaining, &err))
      << err;
  EXPECT_EQ(std::string_view(str), "-20"sv);

  std::fill(std::begin(str), std::end(str), '\0');
  const auto min_val = std::numeric_limits<intmax_t>::min();
  const auto min_str = std::to_string(min_val);
  EXPECT_TRUE(
      atb_String_FromInt_i(min_val, K_ATB_INT_DEC, dest, &remaining, &err))
      << err;
  EXPECT_EQ(std::string_view(str), min_str);

  std::fill(std::begin(str), std::end(str), '\0');
  const auto max_val = std::numeric_limits<uintmax_t>::max();
  const auto max_str = std::to_string(max_val);
  EXPECT_TRUE(
      atb_String_FromInt_u(max_val, K_ATB_INT_DEC, dest, &remaining, &err))
      << err;
  EXPECT_EQ(std::string_view(str), max_str);

  // BIN / OCT / HEX / Base 36
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_u(0b110010110101, K_ATB_INT_BIN, dest,
                                   &remaining, &err));
  EXPECT_EQ(std::string_view(str), "110010110101"sv);

  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(
      atb_String_FromInt_u(0134, K_ATB_INT_OCT, dest, &remaining, &err));
  EXPECT_EQ(std::string_view(str), "134"sv);

  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(
      atb_String_FromInt_u(0xCAFEDECA, K_ATB_INT_HEX, dest, &remaining, &err));
  EXPECT_EQ(std::string_view(str), "CAFEDECA"sv);

  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_i(-1, K_ATB_INT_HEX, dest, &remaining, &err));
  EXPECT_EQ(std::string_view(str).size(), sizeof(uintmax_t) * 2u);
  EXPECT_THAT(std::string_view(str), testing::Each('F'));

  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_u(35, 36, dest, &remaining, &err));
  EXPECT_EQ(std::string_view(str), "Z"sv);

  // Destination too small
  std::fill(std::begin(str), std::end(str), '\0');
  remaining = K_ATB_ANYSPAN_INVALID;
  EXPECT_FALSE(atb_String_FromInt_u(
      0xCAFE, K_ATB_INT_HEX, atb_StrSpan_First(dest, 2), &remaining, &err));
  EXPECT_THAT(str, testing::Each('\0'));
  EXPECT_THAT(remaining, FieldsMatch((atb_StrSpan)K_ATB_ANYSPAN_INVALID));
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));

  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_FALSE(atb_String_FromInt_i(
      -12345, K_ATB_INT_DEC, atb_StrSpan_First(dest, 5), &remaining, &err));
  EXPECT_THAT(str, testing::Each('\0'));
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));
}

/*****************************************************************************/
/*                                  ToInt                                    */
/*****************************************************************************/

TEST(AtbStringDeathTest, ToInt) {
  uintmax_t uval = 0;
  intmax_t ival = 0;

  EXPECT_DEBUG_DEATH(atb_String_ToInt_u(K_ATB_ANYSPAN_INVALID, K_ATB_INT_DEC,
                                        &uval, nullptr, K_ATB_ERROR_IGNORED),
                     "IsValid");
  EXPECT_DEBUG_DEATH(
      atb_String_ToInt_u(atb_StrView_From_StrLiteral("1"), K_ATB_INT_DEC,
                         nullptr, nullptr, K_ATB_ERROR_IGNORED),
      "value != NULL");
  EXPECT_DEBUG_DEATH(atb_String_ToInt_u(atb_StrView_From_StrLiteral("1"), 37,
                                        &uval, nullptr, K_ATB_ERROR_IGNORED),
                     "IntBase_IsValid");

  EXPECT_DEBUG_DEATH(atb_String_ToInt_i(K_ATB_ANYSPAN_INVALID, K_ATB_INT_DEC,
                                        &ival, nullptr, K_ATB_ERROR_IGNORED),
                     "IsValid");
  EXPECT_DEBUG_DEATH(
      atb_String_ToInt_i(atb_StrView_From_StrLiteral("1"), K_ATB_INT_DEC,
                         nullptr, nullptr, K_ATB_ERROR_IGNORED),
      "value != NULL");
  EXPECT_DEBUG_DEATH(atb_String_ToInt_i(atb_StrView_From_StrLiteral("1"), -1,
                                        &ival, nullptr, K_ATB_ERROR_IGNORED),
                     "IntBase_IsValid");
}

TEST(AtbStringTest, ToIntUnsigned) {
  atb_Error err;
  uintmax_t val = 999;
  atb_StrView rem = K_ATB_ANYSPAN_INVALID;

  // Nominal & auto-base
  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0u);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("+12345"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 12345u);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0xCaFe"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0xCAFEu);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("+0xCaFe"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0xCAFEu);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0b10110"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0b10110u);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0o755"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0755u);

  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0755"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 0755u);

  // Explicit base 10 does NOT treat leading '0' as octal
  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0755"),
                                 K_ATB_INT_DEC, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 755u);

  // Streaming / partial parse with remaining != NULL
  EXPECT_TRUE(atb_String_ToInt_u(atb_StrView_From_StrLiteral("0xFF, 42"),
                                 K_ATB_INT_AUTO, &val, &rem, &err))
      << err;
  EXPECT_EQ(val, 0xFFu);
  EXPECT_EQ(ToSv(rem), ", 42"sv);

  // UINTMAX_MAX boundary
  const auto max_str = std::to_string(std::numeric_limits<uintmax_t>::max());
  EXPECT_TRUE(
      atb_String_ToInt_u(atb_StrView_From(max_str.data(), max_str.size()),
                         K_ATB_INT_DEC, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, std::numeric_limits<uintmax_t>::max());

  // Overflow: UINTMAX_MAX + 1
  val = 123;
  EXPECT_FALSE(atb_String_ToInt_u(
      atb_StrView_From_StrLiteral("99999999999999999999999999999"),
      K_ATB_INT_DEC, &val, nullptr, &err));
  EXPECT_EQ(val, 123u);
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));

  // Rejects negative sign, empty string, and trailing garbage when
  // remaining==NULL
  EXPECT_FALSE(atb_String_ToInt_u(atb_StrView_From_StrLiteral(""),
                                  K_ATB_INT_DEC, &val, nullptr, &err));
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_INVALID_ARGUMENT}));

  for (auto bad : {"-1"sv, "123abc"sv, "0x"sv, "+"sv, "abc"sv}) {
    EXPECT_FALSE(atb_String_ToInt_u(atb_StrView_From(bad.data(), bad.size()),
                                    K_ATB_INT_AUTO, &val, nullptr, &err))
        << "Input: " << bad;
    EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                              K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN}));
  }

  // Double signs
  for (auto bad : {"++1"sv, "+-1"sv, "+0x"sv}) {
    EXPECT_FALSE(atb_String_ToInt_u(atb_StrView_From(bad.data(), bad.size()),
                                    K_ATB_INT_AUTO, &val, nullptr, &err))
        << "Input: " << bad;
  }
}

TEST(AtbStringTest, ToIntSigned) {
  atb_Error err;
  intmax_t val = 0;
  atb_StrView rem = K_ATB_ANYSPAN_INVALID;

  EXPECT_TRUE(atb_String_ToInt_i(atb_StrView_From_StrLiteral("-42"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, -42);

  EXPECT_TRUE(atb_String_ToInt_i(atb_StrView_From_StrLiteral("+42"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, 42);

  EXPECT_TRUE(atb_String_ToInt_i(atb_StrView_From_StrLiteral("-0x10"),
                                 K_ATB_INT_AUTO, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, -16);

  EXPECT_TRUE(atb_String_ToInt_i(atb_StrView_From_StrLiteral("-123px"),
                                 K_ATB_INT_DEC, &val, &rem, &err))
      << err;
  EXPECT_EQ(val, -123);
  EXPECT_EQ(ToSv(rem), "px"sv);

  // Exact INTMAX_MIN and INTMAX_MAX boundaries
  const auto min_str = std::to_string(std::numeric_limits<intmax_t>::min());
  EXPECT_TRUE(
      atb_String_ToInt_i(atb_StrView_From(min_str.data(), min_str.size()),
                         K_ATB_INT_DEC, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, std::numeric_limits<intmax_t>::min());

  const auto max_str = std::to_string(std::numeric_limits<intmax_t>::max());
  EXPECT_TRUE(
      atb_String_ToInt_i(atb_StrView_From(max_str.data(), max_str.size()),
                         K_ATB_INT_DEC, &val, nullptr, &err))
      << err;
  EXPECT_EQ(val, std::numeric_limits<intmax_t>::max());

  // Overflow: INTMAX_MAX + 1 (fits in uintmax_t, overflows intmax_t)
  const auto overflow_pos = std::to_string(
      static_cast<uintmax_t>(std::numeric_limits<intmax_t>::max()) + 1u);
  val = 77;
  EXPECT_FALSE(atb_String_ToInt_i(
      atb_StrView_From(overflow_pos.data(), overflow_pos.size()), K_ATB_INT_DEC,
      &val, nullptr, &err));
  EXPECT_EQ(val, 77);
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));

  // Underflow: INTMAX_MIN - 1
  const auto overflow_neg =
      "-" +
      std::to_string(
          static_cast<uintmax_t>(std::numeric_limits<intmax_t>::max()) + 2u);
  EXPECT_FALSE(atb_String_ToInt_i(
      atb_StrView_From(overflow_neg.data(), overflow_neg.size()), K_ATB_INT_DEC,
      &val, nullptr, &err));
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));

  // Double signs
  for (auto bad : {"--1"sv, "+-1"sv, "-+1"sv, "++1"sv, "--0x10"sv}) {
    EXPECT_FALSE(atb_String_ToInt_i(atb_StrView_From(bad.data(), bad.size()),
                                    K_ATB_INT_AUTO, &val, nullptr, &err))
        << "Input: " << bad;
  }
}

TEST(AtbStringTest, SignedNonDecimalRoundTrip) {
  /*
   * Documents the signed non-decimal round-trip asymmetry described in the
   * atb_String_ToInt_i() note (atb/string.h): in non-decimal bases,
   * FromInt_i() emits the two's-complement unsigned bit pattern of negative
   * values, which ToInt_i() rejects with VALUE_TOO_LARGE (the pattern
   * denotes a magnitude > INTMAX_MAX). ToInt_u() parses it back.
   */
  char str[80];
  const atb_StrSpan dest = atb_AnySpan_From_Array(str);
  atb_Error err;
  atb_StrSpan remaining = K_ATB_ANYSPAN_INVALID;

  // Decimal: signed round-trip through ToInt_i works ('-' emitted & parsed)
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_i(-1, K_ATB_INT_DEC, dest, &remaining, &err))
      << err;
  const size_t dec_width = atb_String_IntWidth_i(-1, K_ATB_INT_DEC);
  intmax_t ival = 0;
  EXPECT_TRUE(atb_String_ToInt_i(atb_StrView_From(str, dec_width),
                                 K_ATB_INT_DEC, &ival, nullptr, &err))
      << err;
  EXPECT_EQ(ival, -1);

  // Non-decimal (hex): FromInt_i(-1) emits the two's-complement pattern
  std::fill(std::begin(str), std::end(str), '\0');
  EXPECT_TRUE(atb_String_FromInt_i(-1, K_ATB_INT_HEX, dest, &remaining, &err))
      << err;
  const size_t hex_width = atb_String_IntWidth_i(-1, K_ATB_INT_HEX);
  const atb_StrView hex_pattern = atb_StrView_From(str, hex_width);
  EXPECT_EQ(hex_width, sizeof(uintmax_t) * 2u);
  EXPECT_THAT(ToSv(hex_pattern), testing::Each('F'));

  // ToInt_i rejects the pattern: magnitude overflows intmax_t
  ival = 77;
  EXPECT_FALSE(
      atb_String_ToInt_i(hex_pattern, K_ATB_INT_HEX, &ival, nullptr, &err));
  EXPECT_EQ(ival, 77);
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));

  // ToInt_u parses it back; bit-casting restores the original negative value
  uintmax_t uval = 0;
  EXPECT_TRUE(
      atb_String_ToInt_u(hex_pattern, K_ATB_INT_HEX, &uval, nullptr, &err))
      << err;
  // Portable checks first: the parsed unsigned value is numerically the
  // modular (well-defined) signed->unsigned conversion of the original value.
  EXPECT_EQ(uval, std::numeric_limits<uintmax_t>::max());
  EXPECT_EQ(uval, static_cast<uintmax_t>(intmax_t{-1}));
  // The unsigned->signed cast below is implementation-defined in C++17 for
  // out-of-range values; it relies on a two's-complement intmax_t
  // (well-defined since C++20, universal on all supported targets).
  EXPECT_EQ(static_cast<intmax_t>(uval), -1);
}

/*****************************************************************************/
/*                           Cursor Append Helpers                           */
/*****************************************************************************/

TEST(AtbStringTest, CursorAppendChain) {
  char buf[32];
  atb_StrSpan cursor = atb_AnySpan_From_Array(buf);
  atb_Error err;

  bool ok = atb_String_AppendView(&cursor, atb_StrView_From_StrLiteral("id="),
                                  &err) &&
            atb_String_AppendInt_u(&cursor, 42, K_ATB_INT_DEC, &err) &&
            atb_String_AppendView(
                &cursor, atb_StrView_From_StrLiteral(", delta="), &err) &&
            atb_String_AppendInt_i(&cursor, -7, K_ATB_INT_DEC, &err) &&
            atb_String_AppendChar(&cursor, '!', &err);

  ASSERT_TRUE(ok) << err;
  const auto written_len =
      static_cast<std::size_t>(atb_AnySpan_Begin(cursor) - buf);
  EXPECT_EQ(std::string_view(buf, written_len), "id=42, delta=-7!"sv);
  EXPECT_EQ(cursor.size, sizeof(buf) - written_len);

  // Overflow on cursor leaves cursor untouched
  atb_StrSpan small = atb_StrSpan_First(atb_AnySpan_From_Array(buf), 2);
  EXPECT_FALSE(
      atb_String_AppendView(&small, atb_StrView_From_StrLiteral("abc"), &err));
  EXPECT_EQ(small.size, 2u);
  EXPECT_EQ(err, (atb_Error{K_ATB_ERROR_GENERIC,
                            K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE}));
}

} // namespace
} // namespace atb
