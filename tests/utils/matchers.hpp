#pragma once

#include <utility>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace utils {

template <class Pred>
constexpr auto DoNot(Pred &&pred) {
  return [&](auto &&...args) -> bool {
    return not pred(std::forward<decltype(args)>(args)...);
  };
}

} // namespace utils

#define EXPECT_NPRED1(pred, v1) EXPECT_PRED1(::utils::DoNot(pred), v1)
#define EXPECT_NPRED2(pred, v1, v2) EXPECT_PRED2(::utils::DoNot(pred), v1, v2)
#define EXPECT_NPRED3(pred, v1, v2, v3) \
  EXPECT_PRED3(::utils::DoNot(pred), v1, v2, v3)
#define EXPECT_NPRED4(pred, v1, v2, v3, v4) \
  EXPECT_PRED4(::utils::DoNot(pred), v1, v2, v3, v4)

#define AddFieldMatchFor_1(type, val, p1) testing::Field(#p1, &type::p1, val.p1)

#define AddFieldMatchFor_2(type, val, p1, p2) \
  AddFieldMatchFor_1(type, val, p1), AddFieldMatchFor_1(type, val, p2)

#define AddFieldMatchFor_3(type, val, p1, p2, p3) \
  AddFieldMatchFor_2(type, val, p1, p2), AddFieldMatchFor_1(type, val, p3)

#define AddFieldMatchFor_4(type, val, p1, p2, p3, p4) \
  AddFieldMatchFor_3(type, val, p1, p2, p3), AddFieldMatchFor_1(type, val, p4)

#define AddFieldMatchFor_5(type, val, p1, p2, p3, p4, p5) \
  AddFieldMatchFor_4(type, val, p1, p2, p3, p4),          \
      AddFieldMatchFor_1(type, val, p5)

#define AddFieldMatchFor_6(type, val, p1, p2, p3, p4, p5, p6) \
  AddFieldMatchFor_5(type, val, p1, p2, p3, p4, p5),          \
      AddFieldMatchFor_1(type, val, p6)

#define DefineFieldsMatchFor(type, count, ...)                               \
  inline auto FieldsMatch(const type &arg) noexcept {                        \
    return testing::AllOf(AddFieldMatchFor_##count(type, arg, __VA_ARGS__)); \
  }                                                                          \
  static_assert(true)
