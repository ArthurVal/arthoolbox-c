// Copyright 2026 arthoolbox-c contributors
// SPDX-License-Identifier: Apache-2.0

#include "test_span_ints.hpp"

#include <cstdint>
#include <limits>

#include "test_compare.hpp"

#define ATB_INTERNAL_DEFINE_STREAMS(_, NAME, ...)                           \
  auto operator<<(std::ostream &os, atb_Span_##NAME span)->std::ostream & { \
    os << "Span_" #NAME;                                                    \
    atb::StreamSpanTo(os, span);                                            \
    return os;                                                              \
  }                                                                         \
                                                                            \
  auto operator<<(std::ostream &os, atb_View_##NAME view)->std::ostream & { \
    os << "View_" #NAME;                                                    \
    atb::StreamSpanTo(os, view);                                            \
    return os;                                                              \
  }

ATB_INTS_X_FOREACH(ATB_INTERNAL_DEFINE_STREAMS)

#undef ATB_INTERNAL_DEFINE_STREAMS

namespace atb {
namespace {

TEST(AtbSpanIntsDeathTest, AsBytes) {
  EXPECT_DEBUG_DEATH(atb_Span_u32_AsBytes(K_ATB_ANYSPAN_INVALID), "IsValid");
  EXPECT_DEBUG_DEATH(atb_View_i64_AsBytes(K_ATB_ANYSPAN_INVALID), "IsValid");

  std::uint64_t dummy = 0;
  constexpr std::size_t k_overflow_len =
      (std::numeric_limits<std::size_t>::max() / sizeof(std::uint64_t)) + 1u;

  EXPECT_DEBUG_DEATH(
      atb_Span_u64_AsBytes(atb_Span_u64_From(&dummy, k_overflow_len)),
      "size_bytes");
  EXPECT_DEBUG_DEATH(
      atb_View_u64_AsBytes(atb_View_u64_From(&dummy, k_overflow_len)),
      "size_bytes");
}

TEST(AtbSpanIntsTest, AsBytes) {
  std::uint64_t arr_u64[] = {1, 2, 3, 4};
  atb_Span_u64 span_u64 = atb_AnySpan_From_Array(arr_u64);

  auto bytes = atb_Span_u64_AsBytes(span_u64);
  EXPECT_EQ(static_cast<void *>(bytes.data),
            static_cast<void *>(span_u64.data));
  EXPECT_EQ(bytes.size, sizeof(arr_u64));

  const std::int32_t arr_i32[] = {-1, 0, 42};
  atb_View_i32 view_i32 = atb_AnySpan_From_Array(arr_i32);

  auto ro_bytes = atb_View_i32_AsBytes(view_i32);
  EXPECT_EQ(static_cast<void const *>(ro_bytes.data),
            static_cast<void const *>(view_i32.data));
  EXPECT_EQ(ro_bytes.size, sizeof(arr_i32));

  // Mutating through writable byte span updates underlying integer storage
  std::uint32_t word = 0;
  auto word_bytes = atb_Span_u32_AsBytes(atb_Span_u32_From(&word, 1));
  std::uint8_t fill_byte = 0xFFu;
  atb_Span_u8_Fill(word_bytes, &fill_byte);
  EXPECT_EQ(word, 0xFFFFFFFFu);

  // Empty span remains valid and has 0 bytes
  auto empty_bytes = atb_Span_u64_AsBytes(atb_Span_u64_First(span_u64, 0));
  EXPECT_TRUE(atb_Span_u8_IsValid(empty_bytes));
  EXPECT_EQ(empty_bytes.size, 0u);
}

TEST(AtbSpanIntsTest, SignedCompare) {
  std::int32_t neg[] = {-5, 10};
  std::int32_t pos[] = {2, 10};

  EXPECT_EQ(atb_Span_i32_Compare(atb_AnySpan_From_Array(neg),
                                 atb_AnySpan_From_Array(pos)),
            K_ATB_CMP_LESS);
  EXPECT_TRUE(atb_Span_i32_Lt(atb_AnySpan_From_Array(neg),
                              atb_AnySpan_From_Array(pos)));

  const std::int64_t min_arr[] = {std::numeric_limits<std::int64_t>::min()};
  const std::int64_t max_arr[] = {std::numeric_limits<std::int64_t>::max()};
  EXPECT_EQ(atb_View_i64_Compare(atb_AnySpan_From_Array(min_arr),
                                 atb_AnySpan_From_Array(max_arr)),
            K_ATB_CMP_LESS);
}

} // namespace
} // namespace atb
