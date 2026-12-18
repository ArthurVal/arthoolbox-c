// Copyright 2026 arthoolbox-c contributors
// SPDX-License-Identifier: Apache-2.0

#include <algorithm>
#include <cstdint>

#include "atb/allocator/default.h"
#include "test_allocator.hpp"

namespace {

TEST(AtbAllocatorDefaultTest, AllocRelease) {
  atb_Error err = {0, 0};

  auto size = 10u;
  void *mem = nullptr;

  // Fresh allocation with size == 0 fails cleanly
  EXPECT_EQ(atb_Allocator_Alloc(atb_DefaultAllocator(), nullptr, 0, &err),
            nullptr);
  EXPECT_EQ(err, (atb_Error{
                     .category = K_ATB_ERROR_GENERIC,
                     .code = K_ATB_ERROR_GENERIC_INVALID_ARGUMENT,
                 }));

  // malloc
  mem = atb_Allocator_Alloc(atb_DefaultAllocator(), nullptr, size, &err);
  ASSERT_NE(mem, nullptr) << err;
  std::fill_n(static_cast<std::uint8_t *>(mem), size, 0xFFu);

  // Realloc with size == 0 fails without freeing or corrupting `mem`
  err = {0, 0};
  EXPECT_EQ(atb_Allocator_Alloc(atb_DefaultAllocator(), mem, 0, &err), nullptr);
  EXPECT_EQ(err, (atb_Error{
                     .category = K_ATB_ERROR_GENERIC,
                     .code = K_ATB_ERROR_GENERIC_INVALID_ARGUMENT,
                 }));
  EXPECT_TRUE(std::all_of(static_cast<std::uint8_t *>(mem),
                          static_cast<std::uint8_t *>(mem) + size,
                          [](std::uint8_t b) { return b == 0xFFu; }));

  // realloc to larger size preserves initial bytes
  const auto old_size = size;
  size = size * 2;
  void *resized = atb_Allocator_Alloc(atb_DefaultAllocator(), mem, size, &err);
  ASSERT_NE(resized, nullptr) << err;
  mem = resized;

  EXPECT_TRUE(std::all_of(static_cast<std::uint8_t *>(mem),
                          static_cast<std::uint8_t *>(mem) + old_size,
                          [](std::uint8_t b) { return b == 0xFFu; }));
  std::fill_n(static_cast<std::uint8_t *>(mem), size, 0xABu);

  // free
  EXPECT_TRUE(atb_Allocator_Release(atb_DefaultAllocator(), &mem, &err)) << err;
  EXPECT_EQ(mem, nullptr);
}

} // namespace
