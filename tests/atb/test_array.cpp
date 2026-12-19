#include <cstdint>
#include <limits>
#include <vector>

#include "atb/array.h"
#include "gtest/gtest.h"

namespace atb {
namespace {

struct PaddedStruct {
  char tag;
  std::int64_t value;
};

TEST(AtbArrayTest, Size) {
  {
    int arr[20] = {};
    EXPECT_EQ(20u, atb_Array_Size(arr));
  }
  {
    char arr[1] = {0};
    EXPECT_EQ(1u, atb_Array_Size(arr));
  }
  {
    const PaddedStruct arr[7] = {};
    EXPECT_EQ(7u, atb_Array_Size(arr));
  }
  {
    int grid[3][4] = {};
    EXPECT_EQ(3u, atb_Array_Size(grid));
    EXPECT_EQ(4u, atb_Array_Size(grid[0]));
  }
}

TEST(AtbArrayTest, BoundariesAndPrecedence) {
  int arr[] = {10, 20, 30, 40};

  EXPECT_EQ(atb_Array_Begin(arr), &arr[0]);
  EXPECT_EQ(atb_Array_End(arr), &arr[0] + 4);
  EXPECT_EQ(atb_Array_RBegin(arr), &arr[3]);

  // Verify macro parenthesization / operator precedence
  EXPECT_EQ(*atb_Array_Begin(arr), 10);
  EXPECT_EQ(*atb_Array_RBegin(arr), 40);
  EXPECT_EQ(atb_Array_End(arr) - atb_Array_Begin(arr), 4);

  // Single-element array: Begin == RBegin, End == Begin + 1
  int single[] = {99};
  EXPECT_EQ(atb_Array_Begin(single), atb_Array_RBegin(single));
  EXPECT_EQ(*atb_Array_RBegin(single), 99);
  EXPECT_EQ(atb_Array_End(single), atb_Array_Begin(single) + 1);
}

TEST(AtbArrayTest, IsOutOfRange) {
  int arr[20] = {0};

  // Signed indices
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::numeric_limits<int>::min()));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, -20));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, -1));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, 0));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, 5));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, 19));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, 20));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, 0xff));

  // Unsigned indices (size_t)
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::size_t{0}));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::size_t{19}));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::size_t{20}));
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::size_t>::max()));

  // Unsigned indices (uint32_t): the uintmax_t comparison must keep the check
  // correct for unsigned types (issue #20)
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::uint32_t{0}));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::uint32_t{19}));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::uint32_t{20}));
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::uint32_t>::max()));

  // Boundaries: idx == size - 1 is in range, idx == size is not
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, atb_Array_Size(arr) - 1));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, atb_Array_Size(arr)));

  // Negative indices of various signed widths
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, static_cast<signed char>(-1)));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, static_cast<short>(-1)));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, -1L));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::int64_t{-1}));

  // 64 bits unsigned values above UINT32_MAX must not be truncated (e.g.
  // 0x100000000 must not wrap to 0, nor 0x100000005 to 5)
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::uint64_t{0x100000000}));
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, std::uint64_t{0x100000005}));
  EXPECT_TRUE(atb_Array_IsOutOfRange(
      arr, std::uint64_t{std::numeric_limits<std::uint32_t>::max()} + 1));
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::uint64_t>::max()));

  // Extremes of the widest integer types
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::intmax_t>::min()));
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::intmax_t>::max()));
  EXPECT_TRUE(
      atb_Array_IsOutOfRange(arr, std::numeric_limits<std::uintmax_t>::max()));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::intmax_t{0}));
  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, std::uintmax_t{19}));
}

TEST(AtbArrayTest, IsOutOfRangeEvaluatesIdxOnce) {
  int arr[4] = {0};
  int i = 0;

  EXPECT_FALSE(atb_Array_IsOutOfRange(arr, i++));
  EXPECT_EQ(i, 1);

  i = -1;
  EXPECT_TRUE(atb_Array_IsOutOfRange(arr, i++));
  EXPECT_EQ(i, 0);
}

TEST(AtbArrayTest, ForEachForward) {
  const int arr[] = {10, 20, 30, 40};
  const int *v = nullptr;

  // Full traversal (Unsafe) on const array
  std::vector<int> visited;
  atb_Array_ForEachUnsafe(v, arr) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{10, 20, 30, 40}));
  EXPECT_EQ(v, atb_Array_End(arr));

  // Predicate true on first element -> 0 iterations
  visited.clear();
  atb_Array_ForEach(v, arr, *v == 10) { visited.push_back(*v); }
  EXPECT_TRUE(visited.empty());
  EXPECT_EQ(v, &arr[0]);

  // Predicate true in the middle
  visited.clear();
  atb_Array_ForEach(v, arr, *v == 30) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{10, 20}));
  EXPECT_EQ(v, &arr[2]);

  // Predicate true on last element
  visited.clear();
  atb_Array_ForEach(v, arr, *v == 40) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{10, 20, 30}));
  EXPECT_EQ(v, &arr[3]);

  // Predicate never true -> visits all, ends at End(arr)
  visited.clear();
  atb_Array_ForEach(v, arr, *v == 999) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{10, 20, 30, 40}));
  EXPECT_EQ(v, atb_Array_End(arr));
}

TEST(AtbArrayTest, ForEachReverse) {
  const int arr[] = {10, 20, 30, 40};
  const int *v = nullptr;

  // Full traversal (Unsafe) on const array
  std::vector<int> visited;
  atb_Array_RForEachUnsafe(v, arr) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{40, 30, 20, 10}));
  EXPECT_EQ(v, atb_Array_Begin(arr));

  // Predicate true on first visited element (last in array) -> 0 iterations
  visited.clear();
  atb_Array_RForEach(v, arr, *v == 40) { visited.push_back(*v); }
  EXPECT_TRUE(visited.empty());
  EXPECT_EQ(v, &arr[3]);

  // Predicate true in the middle
  visited.clear();
  atb_Array_RForEach(v, arr, *v == 20) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{40, 30}));
  EXPECT_EQ(v, &arr[1]);

  // Predicate true on last visited element (first in array)
  visited.clear();
  atb_Array_RForEach(v, arr, *v == 10) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{40, 30, 20}));
  EXPECT_EQ(v, &arr[0]);

  // Predicate never true -> visits all, stops cleanly at Begin(arr) (no UB!)
  visited.clear();
  atb_Array_RForEach(v, arr, *v == 999) { visited.push_back(*v); }
  EXPECT_EQ(visited, (std::vector<int>{40, 30, 20, 10}));
  EXPECT_EQ(v, atb_Array_Begin(arr));
}

TEST(AtbArrayTest, SingleElementAndControlFlow) {
  // Single-element array forward & reverse
  int single[] = {42};
  int *p = nullptr;
  int count = 0;

  atb_Array_ForEachUnsafe(p, single) {
    EXPECT_EQ(*p, 42);
    ++count;
  }
  EXPECT_EQ(count, 1);

  count = 0;
  atb_Array_RForEachUnsafe(p, single) {
    EXPECT_EQ(*p, 42);
    ++count;
  }
  EXPECT_EQ(count, 1);

  // `continue` and `break` inside RForEachUnsafe + mutation
  int nums[] = {1, 2, 3, 4, 5};
  std::vector<int> kept;
  atb_Array_RForEachUnsafe(p, nums) {
    if (*p == 4) continue; // Must skip 4 without infinite loop
    if (*p == 1) break;    // Must stop at 1
    *p *= 10;
    kept.push_back(*p);
  }
  EXPECT_EQ(kept, (std::vector<int>{50, 30, 20}));
  EXPECT_EQ(nums[0], 1);
  EXPECT_EQ(nums[1], 20);
  EXPECT_EQ(nums[3], 4);
  EXPECT_EQ(nums[4], 50);
}

} // namespace
} // namespace atb
