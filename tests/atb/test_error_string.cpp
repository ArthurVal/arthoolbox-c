#include <string_view>

#include "atb/error/string.h"
#include "test_error.hpp"
#include "utils/random.hpp"

namespace atb {
namespace {

TEST(AtbErrorStringTest, CanonicalText) {
  const struct {
    atb_Error value;
    std::string_view text;
  } cases[] = {
      {{0, 0}, "00000000:0"},
      {{42, -1}, "0000002A:-1"},
      {{UINT32_MAX, INT32_MIN}, "FFFFFFFF:-2147483648"},
      {{0xABCDEF00, INT32_MAX}, "ABCDEF00:2147483647"},
  };
  for (const auto &item : cases) {
    SCOPED_TRACE(item.text);
    char buf[K_ATB_ERROR_STR_CAPACITY];
    size_t written = 0;
    ASSERT_TRUE(
        atb_Error_ToString(item.value, {buf, item.text.size() + 1}, &written));
    EXPECT_EQ(item.text.size(), written);
    EXPECT_EQ(item.text, std::string_view(buf, item.text.size()));
    EXPECT_EQ('\0', buf[item.text.size()]);
    atb_Error parsed{};
    ASSERT_TRUE(
        atb_Error_FromString({item.text.data(), item.text.size()}, &parsed));
    EXPECT_EQ(item.value, parsed);
  }
}

TEST(AtbErrorStringTest, RespectsViewLengthAndAcceptsLowercase) {
  atb_Error parsed{};
  ASSERT_TRUE(atb_Error_FromString({"abcdef01:7!", 10}, &parsed));
  EXPECT_EQ(atb_Error_Make(0xABCDEF01, 7), parsed);
  char buf[K_ATB_ERROR_STR_CAPACITY];
  EXPECT_TRUE(atb_Error_ToString(parsed, {buf, sizeof(buf)}, nullptr));
}

TEST(AtbErrorStringTest, InvalidOutput) {
  char buf[10] = "untouched";
  size_t written = 42;
  EXPECT_FALSE(atb_Error_ToString({}, {buf, sizeof(buf)}, &written));
  EXPECT_STREQ("untouched", buf);
  EXPECT_FALSE(atb_Error_ToString({}, {nullptr, 0}, &written));
  EXPECT_EQ(42u, written);
}

TEST(AtbErrorStringTest, RejectsMalformedAndOutOfRangeValues) {
  const std::string_view invalid[] = {"",
                                      "0000000:1",
                                      "000000000:1",
                                      "G0000000:0",
                                      "+0000000:1",
                                      "00000000=1",
                                      "00000000:",
                                      "00000000:-",
                                      "00000000:+1",
                                      "00000000:00",
                                      "00000000:-0",
                                      "00000000:-01",
                                      "00000000:1 ",
                                      "00000000: 1",
                                      "00000000:2147483648",
                                      "00000000:-2147483649",
                                      "00000000:123456789012",
                                      {"00000000:1\0x", 12}};
  auto err = atb_Error_Make(123, 42);
  EXPECT_FALSE(atb_Error_FromString({nullptr, 0}, &err));
  EXPECT_FALSE(atb_Error_FromString({"00000000:0", 10}, nullptr));
  for (auto text : invalid) {
    SCOPED_TRACE(text);
    EXPECT_FALSE(atb_Error_FromString({text.data(), text.size()}, &err));
    EXPECT_EQ(atb_Error_Make(123, 42), err);
  }
}

TEST(AtbErrorStringTest, RandomRoundTrip) {
  utils::Random rng;
  for (int i = 0; i < 512; ++i) {
    const auto value =
        atb_Error_FromU64(rng.UniformInt<uint64_t>(0, UINT64_MAX));
    SCOPED_TRACE(value);
    char buf[K_ATB_ERROR_STR_CAPACITY];
    size_t written = 0;
    ASSERT_TRUE(atb_Error_ToString(value, {buf, sizeof(buf)}, &written));
    atb_Error parsed{};
    ASSERT_TRUE(atb_Error_FromString({buf, written}, &parsed));
    EXPECT_EQ(value, parsed);
  }
}

} // namespace
} // namespace atb
