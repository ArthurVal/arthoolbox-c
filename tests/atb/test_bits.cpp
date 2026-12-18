// Copyright 2026 arthoolbox-c contributors
// SPDX-License-Identifier: Apache-2.0

#include <cstdint>

#include "atb/bits.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

// Verify ATB_BIT and ATB_BITMASK_RANGE work as compile-time enum constants
enum TestRegFlags : std::uint64_t {
  K_FLAG_EN = ATB_BIT(0),
  K_FLAG_IRQ = ATB_BIT(1),
  K_FLAG_SIGN31 = ATB_BIT(31),
  K_FLAG_MSB63 = ATB_BIT(63),
  K_FIELD_NIBBLE = ATB_BITMASK_RANGE(7, 4),
};

TEST(AtbBitsTest, BitAndRange) {
  EXPECT_EQ(UINT64_C(0x1), ATB_BIT(0));
  EXPECT_EQ(UINT64_C(0x2), ATB_BIT(1));
  EXPECT_EQ(UINT64_C(1) << 31, ATB_BIT(31));
  EXPECT_EQ(UINT64_C(1) << 32, ATB_BIT(32));
  EXPECT_EQ(UINT64_C(1) << 63, ATB_BIT(63));

  // Contiguous ranges (GENMASK)
  EXPECT_EQ(UINT64_C(0x1), ATB_BITMASK_RANGE(0, 0));
  EXPECT_EQ(UINT64_C(1) << 63, ATB_BITMASK_RANGE(63, 63));
  EXPECT_EQ(UINT64_C(0xF0), ATB_BITMASK_RANGE(7, 4));
  EXPECT_EQ(UINT64_C(0xFFFFFFFF), ATB_BITMASK_RANGE(31, 0));
  EXPECT_EQ(UINT64_C(0xFFFFFFFF00000000), ATB_BITMASK_RANGE(63, 32));
  EXPECT_EQ(~UINT64_C(0), ATB_BITMASK_RANGE(63, 0));

  // Operator precedence
  EXPECT_EQ(~UINT64_C(0xF0), ~ATB_BITMASK_RANGE(7, 4));
}

TEST(AtbBitsTest, HasAllAndHasAny) {
  constexpr std::uint64_t mask = K_FLAG_EN | K_FLAG_IRQ;

  EXPECT_TRUE(atb_Bits_HasAll(0b1, K_FLAG_EN));
  EXPECT_FALSE(atb_Bits_HasAll(0b1, K_FLAG_IRQ));
  EXPECT_TRUE(atb_Bits_HasAll(0b11, mask));
  EXPECT_TRUE(atb_Bits_HasAll(0b1011, mask));
  EXPECT_FALSE(atb_Bits_HasAll(0b10, mask));
  EXPECT_FALSE(atb_Bits_HasAll(0b01, mask));

  EXPECT_TRUE(atb_Bits_HasAny(0b10, mask));
  EXPECT_TRUE(atb_Bits_HasAny(0b01, mask));
  EXPECT_FALSE(atb_Bits_HasAny(0b1100, mask));

  // High 64-bit flags
  EXPECT_TRUE(atb_Bits_HasAll(K_FLAG_SIGN31 | K_FLAG_MSB63, K_FLAG_MSB63));
}

TEST(AtbBitsTest, SetClearToggleAcrossWidths) {
  // Narrow type (uint8_t) - checks no narrowing/promotion issues
  std::uint8_t u8 = 0;
  ATB_BITS_Set(u8, ATB_BIT(0) | ATB_BIT(7));
  EXPECT_EQ(u8, 0x81u);

  ATB_BITS_Toggle(u8, ATB_BIT(0) | ATB_BIT(3));
  EXPECT_EQ(u8, 0x88u);

  ATB_BITS_Clear(u8, K_FIELD_NIBBLE | ATB_BIT(7));
  EXPECT_EQ(u8, 0x08u);

  // Full 64-bit width
  std::uint64_t u64 = 0;
  ATB_BITS_Set(u64, K_FLAG_EN | K_FLAG_SIGN31 | K_FLAG_MSB63);
  EXPECT_TRUE(atb_Bits_HasAll(u64, K_FLAG_EN | K_FLAG_SIGN31 | K_FLAG_MSB63));

  // Clearing with a small int literal mask on a 64-bit target must NOT
  // clobber upper 32 bits!
  ATB_BITS_Clear(u64, 0x1);
  EXPECT_FALSE(atb_Bits_HasAny(u64, K_FLAG_EN));
  EXPECT_TRUE(atb_Bits_HasAll(u64, K_FLAG_SIGN31 | K_FLAG_MSB63));
}

} // namespace
} // namespace atb
