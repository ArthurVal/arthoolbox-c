// Copyright 2026 arthoolbox-c contributors
// SPDX-License-Identifier: Apache-2.0

#include "atb/macro.h"
#include "gtest/gtest.h"

namespace {

TEST(AtbMacroTest, ARGN) {
  EXPECT_EQ(0, ATB_VA_ARGN());
  EXPECT_EQ(1, ATB_VA_ARGN(1));
  EXPECT_EQ(2, ATB_VA_ARGN(1, 1));
  EXPECT_EQ(2, ATB_VA_ARGN(1, 'v'));
  EXPECT_EQ(5, ATB_VA_ARGN(1, 'v', 1, 'v', 1));
  EXPECT_EQ(
      200,
      ATB_VA_ARGN(
          1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
          21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37,
          38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54,
          55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
          72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88,
          89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104,
          105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118,
          119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132,
          133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146,
          147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160,
          161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174,
          175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188,
          189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200));
}

#define TEST_COUCOU_0 0
#define TEST_COUCOU_1 1
#define TEST_COUCOU_2 2

TEST(AtbMacroTest, TKN_CAT) {
  EXPECT_EQ(1234, ATB_TKN_CAT(1234));
  EXPECT_EQ(1234, ATB_TKN_CAT(123, 4));
  EXPECT_EQ(1234, ATB_TKN_CAT(12, 34));
  EXPECT_EQ(1234, ATB_TKN_CAT(1, 234));
  EXPECT_EQ(1234, ATB_TKN_CAT(1, 2, 34));
  EXPECT_EQ(1234, ATB_TKN_CAT(1, 2, 3, 4));

  EXPECT_EQ(TEST_COUCOU_0, ATB_TKN_CAT(TEST_COUCOU, _0));
  EXPECT_EQ(TEST_COUCOU_1, ATB_TKN_CAT(TEST, _COUCOU, _1));
  EXPECT_EQ(TEST_COUCOU_2, ATB_TKN_CAT(TEST, _COU, COU_, 2));
  EXPECT_EQ(TEST_COUCOU_2, ATB_TKN_CAT(T, E, S, T, _, C, O, U, C, OU_2));
  EXPECT_EQ(TEST_COUCOU_2, ATB_TKN_CAT(T, E, S, T, _, C, O, U, C, OU_2));

  // Tokens are evaluated
  EXPECT_EQ(TEST_COUCOU_0, ATB_TKN_CAT(TEST_COUCOU_, TEST_COUCOU_0));
}

TEST(AtbMacroTest, TKN_STR) {
  EXPECT_STREQ("0", ATB_TKN_STR(0));
  EXPECT_STREQ("0", ATB_TKN_STR(TEST_COUCOU_0));
}

TEST(AtbMacroTest, IS_VOID) {
  EXPECT_EQ(ATB_IS_VOID(void), 1);
  EXPECT_EQ(ATB_IS_VOID(int), 0);
  EXPECT_EQ(ATB_IS_VOID(float), 0);
}

} // namespace
