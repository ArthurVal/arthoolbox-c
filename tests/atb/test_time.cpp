#include "test_time.hpp"
using namespace std::chrono_literals;

namespace atb {
namespace {

// atb_timespec_INIT_FROM is advertised as usable as a static initializer:
// these are constant-initialized at namespace scope.
const timespec k_static_init_ms = atb_timespec_INIT_FROM(1300, K_ATB_MS);
const timespec k_static_init_ns = atb_timespec_INIT_FROM(100, K_ATB_NS);
const timespec k_static_init_3_2 = atb_timespec_INIT_FROM(1, (atb_Ratio{3, 2}));
const timespec k_static_init_1_7 = atb_timespec_INIT_FROM(1, (atb_Ratio{1, 7}));
const timespec k_static_init_5_2 = atb_timespec_INIT_FROM(3, (atb_Ratio{5, 2}));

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

TEST(AtbTimeTest, FromRatio) {
  // Regression test: tv_nsec must be ((stamp * num) % den) * 1e9 / den.
  // The previous formula scaled the remainder by (1e9 * num / den) instead,
  // yielding invalid timespecs (tv_nsec >= 1e9) whenever num != 1.

  // num != 1, den divides 1e9
  EXPECT_THAT((atb_timespec_FROM(1, (atb_Ratio{3, 2}))),
              FieldsMatch(timespec{1, 500'000'000}));
  EXPECT_THAT((atb_timespec_FROM(2, (atb_Ratio{3, 2}))),
              FieldsMatch(timespec{3, 0}));
  EXPECT_THAT((atb_timespec_FROM(7, (atb_Ratio{3, 2}))),
              FieldsMatch(timespec{10, 500'000'000}));
  EXPECT_THAT((atb_timespec_FROM(1, (atb_Ratio{5, 2}))),
              FieldsMatch(timespec{2, 500'000'000}));
  EXPECT_THAT((atb_timespec_FROM(3, (atb_Ratio{5, 2}))),
              FieldsMatch(timespec{7, 500'000'000}));
  EXPECT_THAT((atb_timespec_FROM(5, (atb_Ratio{5, 2}))),
              FieldsMatch(timespec{12, 500'000'000}));

  // den does NOT divide 1e9: requires the exact floor of rem * 1e9 / den
  EXPECT_THAT((atb_timespec_FROM(1, (atb_Ratio{1, 7}))),
              FieldsMatch(timespec{0, 142'857'142}));
  EXPECT_THAT((atb_timespec_FROM(2, (atb_Ratio{1, 7}))),
              FieldsMatch(timespec{0, 285'714'285}));
  EXPECT_THAT((atb_timespec_FROM(1, (atb_Ratio{2, 7}))),
              FieldsMatch(timespec{0, 285'714'285}));
  EXPECT_THAT((atb_timespec_FROM(2, (atb_Ratio{2, 7}))),
              FieldsMatch(timespec{0, 571'428'571}));
  EXPECT_THAT((atb_timespec_FROM(5, (atb_Ratio{2, 7}))),
              FieldsMatch(timespec{1, 428'571'428}));
  EXPECT_THAT((atb_timespec_FROM(1, (atb_Ratio{1, 3}))),
              FieldsMatch(timespec{0, 333'333'333}));
  EXPECT_THAT((atb_timespec_FROM(4, (atb_Ratio{1, 3}))),
              FieldsMatch(timespec{1, 333'333'333}));

  // num == 1: predefined ratios must keep working
  EXPECT_THAT((atb_timespec_FROM(2, K_ATB_NS)), FieldsMatch(timespec{0, 2}));
  EXPECT_THAT((atb_timespec_FROM(1234567, K_ATB_US)),
              FieldsMatch(timespec{1, 234'567'000}));
  EXPECT_THAT((atb_timespec_FROM(100, K_ATB_MS)),
              FieldsMatch(timespec{0, 100'000'000}));
  EXPECT_THAT((atb_timespec_FROM(1, K_ATB_SEC)), FieldsMatch(timespec{1, 0}));

  // Large remainder: rem * 1e9 overflows 32 bits, requiring the 64-bit
  // intermediate (3999999999 * 1e9 ~= 4e18)
  EXPECT_THAT((atb_timespec_FROM(3999999999LL, (atb_Ratio{1, 4000000000U}))),
              FieldsMatch(timespec{0, 999'999'999}));

  // atb_timespec_INIT_FROM used directly (runtime aggregate initialization)
  const timespec ts = atb_timespec_INIT_FROM(1, (atb_Ratio{3, 2}));
  EXPECT_THAT(ts, FieldsMatch(timespec{1, 500'000'000}));
}

TEST(AtbTimeTest, InitFromStaticInit) {
  EXPECT_THAT(k_static_init_ms, FieldsMatch(timespec{1, 300'000'000}));
  EXPECT_THAT(k_static_init_ns, FieldsMatch(timespec{0, 100}));
  EXPECT_THAT(k_static_init_3_2, FieldsMatch(timespec{1, 500'000'000}));
  EXPECT_THAT(k_static_init_1_7, FieldsMatch(timespec{0, 142'857'142}));
  EXPECT_THAT(k_static_init_5_2, FieldsMatch(timespec{7, 500'000'000}));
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

  // Failure (< 1s ratio -> exercises stamp_ToNs overflow)
  ts = {-1, -1};
  EXPECT_FALSE(
      atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_MS));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));

  ts = {-1, -1};
  EXPECT_FALSE(
      atb_timespec_Set(&ts, std::numeric_limits<uint64_t>::max(), K_ATB_US));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));

  // Failure (< 1s ratio -> exercises stamp_ToNs Ratio_Compare/Div u32 overflow:
  // 5 * 1'000'000'000 > UINT32_MAX)
  ts = {-1, -1};
  EXPECT_FALSE(atb_timespec_Set(
      &ts, 1, atb_Ratio{5, std::numeric_limits<uint32_t>::max()}));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));

  // Failure (< 1s ratio -> exercises stamp_ToNs Ratio_Compare u32 overflow:
  // gcd(7, UINT32_MAX) == 1, and 7 * 1'000'000'000 > UINT32_MAX)
  ts = {-1, -1};
  EXPECT_FALSE(atb_timespec_Set(
      &ts, 1, atb_Ratio{7, std::numeric_limits<uint32_t>::max()}));
  EXPECT_THAT(ts, FieldsMatch(timespec{-1, -1}));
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
