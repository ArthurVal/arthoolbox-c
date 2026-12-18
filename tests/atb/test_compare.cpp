#include "test_compare.hpp"

#include <iomanip>

namespace atb {
namespace {

static inline bool FromEq_Eq(int lhs, int rhs) { return lhs == rhs; }
ATB_CMP_DEFINE_FROM_EQ(static inline, FromEq_, int);

static inline bool FromNe_Ne(int lhs, int rhs) { return lhs != rhs; }
ATB_CMP_DEFINE_FROM_NE(static inline, FromNe_, int);

static inline bool FromGt_Gt(int lhs, int rhs) { return lhs > rhs; }
ATB_CMP_DEFINE_FROM_GT(static inline, FromGt_, int);

static inline bool FromLt_Lt(int lhs, int rhs) { return lhs < rhs; }
ATB_CMP_DEFINE_FROM_LT(static inline, FromLt_, int);

static inline bool FromGe_Ge(int lhs, int rhs) { return lhs >= rhs; }
ATB_CMP_DEFINE_FROM_GE(static inline, FromGe_, int);

static inline bool FromLe_Le(int lhs, int rhs) { return lhs <= rhs; }
ATB_CMP_DEFINE_FROM_LE(static inline, FromLe_, int);

ATB_CMP_DECLARE_ALL(static inline, Unsafe_, int);
static inline int Unsafe_Compare(int lhs, int rhs) { return lhs - rhs; }
ATB_CMP_DEFINE_ALL_FROM_UNSAFE_COMPARE(static inline, Unsafe_, int);

// Sentinel value -999 simulates an incomparable / failed comparison
ATB_CMP_DECLARE_ALL(static inline, Safe_, int);
static inline bool Safe_Compare(int lhs, int rhs, int *res) {
  if ((lhs == -999) || (rhs == -999)) return false;
  *res = lhs - rhs;
  return true;
}
ATB_CMP_DEFINE_ALL_FROM_SAFE_COMPARE(static inline, Safe_, int);

TEST(AtbCompareTest, AtbCmpType) {
  EXPECT_EQ(K_ATB_CMP_EQUAL, 0);
  EXPECT_GT(K_ATB_CMP_GREATER, 0);
  EXPECT_LT(K_ATB_CMP_LESS, 0);
}

TEST(AtbCompareTest, DefineFromEqAndNe) {
  EXPECT_FALSE(FromEq_Ne(5, 5));
  EXPECT_TRUE(FromEq_Ne(5, 6));

  EXPECT_TRUE(FromNe_Eq(5, 5));
  EXPECT_FALSE(FromNe_Eq(5, 6));
}

template <class LtFn, class GtFn, class LeFn, class GeFn>
void ExpectOrderRelations(LtFn lt, GtFn gt, LeFn le, GeFn ge) {
  // Equal (5 vs 5)
  EXPECT_FALSE(lt(5, 5));
  EXPECT_FALSE(gt(5, 5));
  EXPECT_TRUE(le(5, 5));
  EXPECT_TRUE(ge(5, 5));

  // Less (3 vs 7)
  EXPECT_TRUE(lt(3, 7));
  EXPECT_FALSE(gt(3, 7));
  EXPECT_TRUE(le(3, 7));
  EXPECT_FALSE(ge(3, 7));

  // Greater (7 vs 3)
  EXPECT_FALSE(lt(7, 3));
  EXPECT_TRUE(gt(7, 3));
  EXPECT_FALSE(le(7, 3));
  EXPECT_TRUE(ge(7, 3));
}

TEST(AtbCompareTest, DefineFromSingleOrderOp) {
  ExpectOrderRelations(FromGt_Lt, FromGt_Gt, FromGt_Le, FromGt_Ge);
  ExpectOrderRelations(FromLt_Lt, FromLt_Gt, FromLt_Le, FromLt_Ge);
  ExpectOrderRelations(FromGe_Lt, FromGe_Gt, FromGe_Le, FromGe_Ge);
  ExpectOrderRelations(FromLe_Lt, FromLe_Gt, FromLe_Le, FromLe_Ge);
}

TEST(AtbCompareTest, DefineAllFromUnsafeCompare) {
  EXPECT_TRUE(Unsafe_Eq(4, 4));
  EXPECT_FALSE(Unsafe_Ne(4, 4));
  ExpectOrderRelations(Unsafe_Lt, Unsafe_Gt, Unsafe_Le, Unsafe_Ge);
}

TEST(AtbCompareTest, DefineAllFromSafeCompare) {
  EXPECT_TRUE(Safe_Eq(4, 4));
  EXPECT_FALSE(Safe_Ne(4, 4));
  ExpectOrderRelations(Safe_Lt, Safe_Gt, Safe_Le, Safe_Ge);

  // When Compare returns false, ALL predicates must return false
  EXPECT_FALSE(Safe_Eq(-999, -999));
  EXPECT_FALSE(Safe_Ne(-999, 1));
  EXPECT_FALSE(Safe_Lt(-999, 1));
  EXPECT_FALSE(Safe_Gt(1, -999));
  EXPECT_FALSE(Safe_Le(-999, -999));
  EXPECT_FALSE(Safe_Ge(-999, -999));
}

} // namespace
} // namespace atb

auto operator<<(std::ostream &os, atb_Cmp_t cmp_res) -> std::ostream & {
  os << static_cast<int>(cmp_res);
  os << "(= " << std::quoted(atb::ToString(cmp_res).value_or("<UNKNOWN>"))
     << ')';
  return os;
}
