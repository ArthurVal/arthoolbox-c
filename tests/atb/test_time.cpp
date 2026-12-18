#include "test_time.hpp"
using namespace std::chrono_literals;

namespace atb {
namespace {

TEST(AtbTimeTest, From) {
  // Test _FROM
  EXPECT_THAT((atb_timespec_FROM(100, K_ATB_NS)),
              FieldsMatch(timespec{0, 100}));

  EXPECT_THAT((atb_timespec_FROM(100, K_ATB_US)),
              FieldsMatch(timespec{0, 100'000}));

  EXPECT_THAT((atb_timespec_FROM(100, K_ATB_MS)),
              FieldsMatch(timespec{0, 100'000'000}));

  EXPECT_THAT((atb_timespec_FROM(1000, K_ATB_MS)), FieldsMatch(timespec{1, 0}));

  EXPECT_THAT((atb_timespec_FROM(1300, K_ATB_MS)),
              FieldsMatch(timespec{1, 300'000'000}));
}

TEST(AtbTimeTest, Set) {
  timespec ts;

  for (auto ratio : {
           K_ATB_NS,
           K_ATB_US,
           K_ATB_MS,
           K_ATB_SEC,
           K_ATB_MINUTES,
           K_ATB_HOURS,
           K_ATB_DAYS,
           K_ATB_WEEKS,
           K_ATB_MONTHS,
           K_ATB_YEARS,
       }) {
    SCOPED_TRACE(ToString(NVALUE(ratio)));

    ts = {-1, -1};
    EXPECT_TRUE(atb_timespec_Set(&ts, 0, ratio));
    EXPECT_THAT(ts, FieldsMatch(timespec{0, 0}));
  }

  EXPECT_TRUE(atb_timespec_Set(&ts, 100, K_ATB_NS));
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 100}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 100, K_ATB_US));
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 100'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 100, K_ATB_MS));
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 100'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1000, K_ATB_MS));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 0}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1300, K_ATB_MS));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 300'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 3, {1, 3}));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 0}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 4, {1, 3}));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 333'333'333}));

  // Non-integer ratios >= 1s keep their fractional part
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {3, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 500'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {5, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{2, 500'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {1500, 1000}));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 500'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 3, {3, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{4, 500'000'000}));

  // Non-integer ratio >= 1s with an exact whole-second result
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 2, {3, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{3, 0}));

  // Exact integer ratios >= 1s are unchanged (whole seconds only)
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 3, {2, 1}));
  EXPECT_THAT(ts, FieldsMatch(timespec{6, 0}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 3, {4, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{6, 0}));

  // Sub-second ratios whose ns conversion used to overflow uint32_t
  // (num * 10^9 > UINT32_MAX, i.e. num >= 5). num <= 4 already worked
  // (4 * 10^9 < UINT32_MAX) and must keep working.
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {3, 1000})); // 3 ms
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 3'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {4, 1000})); // 4 ms (u32 boundary)
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 4'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {5, 1000})); // 5 ms
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 5'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 1, {10, 1000})); // 10 ms
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 10'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 3, {5, 1000})); // 15 ms
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 15'000'000}));

  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(&ts, 500, {5, 1000})); // 2.5 s
  EXPECT_THAT(ts, FieldsMatch(timespec{2, 500'000'000}));

  // Succeeds: UINT64_MAX nanoseconds is ~584.9 years, which fits in 64-bit
  // time_t
  if constexpr (sizeof(ts.tv_sec) >= sizeof(int64_t)) {
    ts = {-1, -1};
    EXPECT_TRUE(
        atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_NS));
    EXPECT_THAT(ts, FieldsMatch(timespec{18446744073, 709551615}));
  }

  // Failure
  ts = {-1, -1};
  EXPECT_FALSE(
      atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_YEARS));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));

  // Failure (>= 1s non-integer ratio -> genuine overflow)
  ts = {-1, -1};
  EXPECT_FALSE(
      atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), {3, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));

  // Large stamps with a < 1s ratio: these used to fail (the total ns
  // overflowed uint64_t) although sec/nsec fit in a 64-bit time_t.
  if constexpr (sizeof(ts.tv_sec) >= sizeof(int64_t)) {
    ts = {-1, -1};
    EXPECT_TRUE(
        atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_MS));
    EXPECT_THAT(ts, FieldsMatch(timespec{18446744073709551, 615'000'000}));

    ts = {-1, -1};
    EXPECT_TRUE(
        atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_US));
    EXPECT_THAT(ts, FieldsMatch(timespec{18446744073709, 551'615'000}));

    // Exact, not a divide-first approximation (which would be ~0.98s off:
    // {8149072528, 800000000})
    ts = {-1, -1};
    EXPECT_TRUE(
        atb_timespec_Set(&ts, 5'000'000'000'000'000'000u,
                         atb_Ratio{7, std::numeric_limits<uint32_t>::max()}));
    EXPECT_THAT(ts, FieldsMatch(timespec{8149072529, 782'790'814}));

    // 3/4 ns per stamp: the remainder is kept (divide-first would be 2ns off)
    ts = {-1, -1};
    EXPECT_TRUE(atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(),
                                 atb_Ratio{3, 4'000'000'000u}));
    EXPECT_THAT(ts, FieldsMatch(timespec{13835058055, 282'163'711}));
  }

  // 5/UINT32_MAX s ~= 1.16 ns -> truncated to 1 ns.
  // Used to fail: stamp_ToNs computed the ns conversion in uint32_t
  // (5 * 1'000'000'000 > UINT32_MAX in Ratio_Compare/Div).
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(
      &ts, 1, atb_Ratio{5, std::numeric_limits<uint32_t>::max()}));
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 1}));

  // 7/UINT32_MAX s ~= 1.63 ns -> truncated to 1 ns.
  // Used to fail: gcd(7, UINT32_MAX) == 1, so reducing the ratio could not
  // prevent the uint32_t overflow (7 * 1'000'000'000 > UINT32_MAX).
  ts = {-1, -1};
  EXPECT_TRUE(atb_timespec_Set(
      &ts, 1, atb_Ratio{7, std::numeric_limits<uint32_t>::max()}));
  EXPECT_THAT(ts, FieldsMatch(timespec{0, 1}));
}

TEST(AtbTimeDeathTest, Set) {
  timespec ts;
  EXPECT_DEBUG_DEATH({ atb_timespec_Set(nullptr, 0, {1, 1}); }, "self != NULL");
  EXPECT_DEBUG_DEATH({ atb_timespec_Set(&ts, 0, {1, 0}); }, "den != 0");
}

TEST(AtbTimeTest, Compare) {
  // TESTS EQ
  for (auto [lhs, rhs] : std::array{
           std::array{timespec{1, 2}, timespec{1, 2}},
           std::array{timespec{3, 2}, timespec{3, 2}},
           std::array{timespec{-3, 2}, timespec{-3, 2}},
           std::array{timespec{-3, -2}, timespec{-3, -2}},
           std::array{ToTimespec(10s), ToTimespec(10000ms)},
       }) {
    SCOPED_TRACE(ToString(NVALUE(lhs), NVALUE(rhs)));

    EXPECT_EQ(K_ATB_CMP_EQUAL, atb_timespec_Compare(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Eq(lhs, rhs));
    EXPECT_FALSE(atb_timespec_Ne(lhs, rhs));

    EXPECT_TRUE(atb_timespec_Ge(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Le(lhs, rhs));
  }

  // TESTS NE
  for (auto [lhs, rhs] : std::array{
           std::array{timespec{1, 2}, timespec{1, 3}},
           std::array{timespec{394, 2}, timespec{2, 4}},
           std::array{timespec{2, 4}, timespec{-10, 23939}},
           std::array{timespec{1, -2}, timespec{-1, -2}},
           std::array{ToTimespec(10s), ToTimespec(10ms)},
       }) {
    SCOPED_TRACE(ToString(NVALUE(lhs), NVALUE(rhs)));

    EXPECT_NE(K_ATB_CMP_EQUAL, atb_timespec_Compare(lhs, rhs));
    EXPECT_FALSE(atb_timespec_Eq(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Ne(lhs, rhs));
  }

  // TESTS GREATER
  for (auto [lhs, rhs] : std::array{
           std::array{timespec{3, 2}, timespec{1, 2}},
           std::array{timespec{3, 4}, timespec{1, 2}},
           std::array{timespec{1, 2}, timespec{-1, 2}},
           std::array{timespec{1, 2}, timespec{1, -2}},
           std::array{timespec{1, -4}, timespec{-1, 2}},
           std::array{timespec{-1, 4}, timespec{-20, 40}},
           std::array{ToTimespec(10s), ToTimespec(10ms)},
       }) {
    SCOPED_TRACE(ToString(NVALUE(lhs), NVALUE(rhs)));

    EXPECT_FALSE(atb_timespec_Eq(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Ne(lhs, rhs));

    EXPECT_EQ(K_ATB_CMP_GREATER, atb_timespec_Compare(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Ge(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Gt(lhs, rhs));

    EXPECT_FALSE(atb_timespec_Le(lhs, rhs));
    EXPECT_FALSE(atb_timespec_Lt(lhs, rhs));
  }

  // TESTS LESS
  for (auto [lhs, rhs] : std::array{
           std::array{timespec{1, 2}, timespec{3, 2}},
           std::array{timespec{1, 2}, timespec{3, 4}},
           std::array{timespec{-1, 2}, timespec{1, 2}},
           std::array{timespec{1, -2}, timespec{1, 2}},
           std::array{timespec{-1, 2}, timespec{1, -4}},
           std::array{timespec{-20, 40}, timespec{-1, 4}},
           std::array{ToTimespec(10us), ToTimespec(10ms)},
       }) {
    SCOPED_TRACE(ToString(NVALUE(lhs), NVALUE(rhs)));

    EXPECT_FALSE(atb_timespec_Eq(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Ne(lhs, rhs));

    EXPECT_EQ(K_ATB_CMP_LESS, atb_timespec_Compare(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Le(lhs, rhs));
    EXPECT_TRUE(atb_timespec_Lt(lhs, rhs));

    EXPECT_FALSE(atb_timespec_Ge(lhs, rhs));
    EXPECT_FALSE(atb_timespec_Gt(lhs, rhs));
  }
}

struct RetryCallPredicateMock {
  MOCK_METHOD(bool, Predicate, (void *), ());

  static auto Inst() -> RetryCallPredicateMock & {
    static auto mock = RetryCallPredicateMock();
    return mock;
  }

  static auto Fn(void *args) -> bool { return Inst().Predicate(args); }
};

template <class InputIt, class ClockType = std::chrono::high_resolution_clock>
constexpr auto WriteStampInto(InputIt d_first) {
  using ::testing::InvokeWithoutArgs;
  return InvokeWithoutArgs(
      [d_first]() mutable { *d_first++ = ClockType::now(); });
}

TEST(AtbTimeTest, RetryCall) {
  using ::testing::_;
  using ::testing::DoAll;
  using ::testing::Return;

  const auto mock_fn = &RetryCallPredicateMock::Fn;
  auto &mock = RetryCallPredicateMock::Inst();
  ON_CALL(mock, Predicate(_)).WillByDefault(Return(true));

  // Test count = 0
  EXPECT_CALL(mock, Predicate(nullptr))
      .WillOnce(Return(false))
      .WillOnce(Return(true))
      .RetiresOnSaturation();

  EXPECT_FALSE(atb_Time_RetryCall({mock_fn, nullptr}, 0, ToTimespec(0s)));

  EXPECT_TRUE(atb_Time_RetryCall({mock_fn, nullptr}, 0, ToTimespec(0s)));

  // Test args ptr
  int foo = 2;
  EXPECT_CALL(mock, Predicate(&foo))
      .WillOnce(Return(false))
      .WillOnce(Return(true))
      .RetiresOnSaturation();

  EXPECT_FALSE(atb_Time_RetryCall({mock_fn, &foo}, 0, ToTimespec(0ns)));
  EXPECT_TRUE(atb_Time_RetryCall({mock_fn, &foo}, 0, ToTimespec(0ns)));

  // Test delays in between calls
  using clk = std::chrono::high_resolution_clock;
  using time_point = clk::time_point;

  constexpr auto delay = 50ms;
  constexpr auto count = 100u;

  std::vector<time_point> stamps;
  stamps.reserve(count + 1);

  EXPECT_CALL(mock, Predicate(nullptr))
      .Times(stamps.capacity())
      .WillRepeatedly(
          DoAll(WriteStampInto(std::back_inserter(stamps)), Return(false)))
      .RetiresOnSaturation();

  auto elapsed = clk::now().time_since_epoch();

  auto succeed =
      atb_Time_RetryCall({mock_fn, nullptr}, count, ToTimespec(delay));

  elapsed = clk::now().time_since_epoch() - elapsed;

  EXPECT_FALSE(succeed);

  auto expected = (count * delay);
  EXPECT_LE(abs(elapsed - expected), expected * 0.05) // 5% error ?
      << ToString(NVALUE(elapsed), NVALUE(expected));

  ASSERT_GE(stamps.size(), 1);
  EXPECT_EQ(stamps.size(), count + 1);

  {
    // Compute the mean
    elapsed = 0ms;

    auto stamp_t_0 = std::cbegin(stamps);
    auto stamp_t_1 = std::next(stamp_t_0);
    for (; stamp_t_1 != std::cend(stamps); ++stamp_t_0, ++stamp_t_1) {
      elapsed += (*stamp_t_1 - *stamp_t_0);
    }
    elapsed /= (stamps.size() - 1);

    // Compare to the expected value
    expected = delay;
    EXPECT_LE(abs(elapsed - expected), expected * 0.05) // 5% error ?
        << ToString(NVALUE(elapsed), NVALUE(expected));
  }
}

TEST(AtbTimeDeathTest, RetryCall) {
  EXPECT_DEBUG_DEATH(atb_Time_RetryCall({nullptr, nullptr}, 0, {});
                     , "function != NULL");
}

} // namespace

} // namespace atb

auto operator<<(std::ostream &os, timespec ts) -> std::ostream & {
  return os << "timespec{.tv_sec=" << ts.tv_sec << ", .tv_nsec=" << ts.tv_nsec
            << "}";
}
