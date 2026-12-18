#pragma once

#include <assert.h> /* static_assert() */

#define ATB_INTERNAL_ARGN_200                                                 \
  200, 199, 198, 197, 196, 195, 194, 193, 192, 191, 190, 189, 188, 187, 186,  \
      185, 184, 183, 182, 181, 180, 179, 178, 177, 176, 175, 174, 173, 172,   \
      171, 170, 169, 168, 167, 166, 165, 164, 163, 162, 161, 160, 159, 158,   \
      157, 156, 155, 154, 153, 152, 151, 150, 149, 148, 147, 146, 145, 144,   \
      143, 142, 141, 140, 139, 138, 137, 136, 135, 134, 133, 132, 131, 130,   \
      129, 128, 127, 126, 125, 124, 123, 122, 121, 120, 119, 118, 117, 116,   \
      115, 114, 113, 112, 111, 110, 109, 108, 107, 106, 105, 104, 103, 102,   \
      101, 100, 99, 98, 97, 96, 95, 94, 93, 92, 91, 90, 89, 88, 87, 86, 85,   \
      84, 83, 82, 81, 80, 79, 78, 77, 76, 75, 74, 73, 72, 71, 70, 69, 68, 67, \
      66, 65, 64, 63, 62, 61, 60, 59, 58, 57, 56, 55, 54, 53, 52, 51, 50, 49, \
      48, 47, 46, 45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, \
      30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, \
      12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0

#define ATB_INTERNAL_ARGN_IMPL_200(                                            \
    _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, \
    _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, \
    _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, \
    _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, \
    _62, _63, _64, _65, _66, _67, _68, _69, _70, _71, _72, _73, _74, _75, _76, \
    _77, _78, _79, _80, _81, _82, _83, _84, _85, _86, _87, _88, _89, _90, _91, \
    _92, _93, _94, _95, _96, _97, _98, _99, _100, _101, _102, _103, _104,      \
    _105, _106, _107, _108, _109, _110, _111, _112, _113, _114, _115, _116,    \
    _117, _118, _119, _120, _121, _122, _123, _124, _125, _126, _127, _128,    \
    _129, _130, _131, _132, _133, _134, _135, _136, _137, _138, _139, _140,    \
    _141, _142, _143, _144, _145, _146, _147, _148, _149, _150, _151, _152,    \
    _153, _154, _155, _156, _157, _158, _159, _160, _161, _162, _163, _164,    \
    _165, _166, _167, _168, _169, _170, _171, _172, _173, _174, _175, _176,    \
    _177, _178, _179, _180, _181, _182, _183, _184, _185, _186, _187, _188,    \
    _189, _190, _191, _192, _193, _194, _195, _196, _197, _198, _199, _200, N, \
    ...)                                                                       \
  N

#define ATB_INTERNAL_ARGN(...) ATB_INTERNAL_ARGN_IMPL_200(__VA_ARGS__)

#define ATB_INTERNAL_TKN_CAT_IMPL(a, b) a##b

#define ATB_INTERNAL_TKN_CAT_0()
#define ATB_INTERNAL_TKN_CAT_1(a) a
#define ATB_INTERNAL_TKN_CAT_2(a, b) ATB_INTERNAL_TKN_CAT_IMPL(a, b)
#define ATB_INTERNAL_TKN_CAT_3(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_2(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_4(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_3(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_5(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_4(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_6(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_5(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_7(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_6(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_8(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_7(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_9(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_8(__VA_ARGS__))
#define ATB_INTERNAL_TKN_CAT_10(a, ...) \
  ATB_INTERNAL_TKN_CAT_2(a, ATB_INTERNAL_TKN_CAT_9(__VA_ARGS__))

#define ATB_INTERNAL_TKN_CAT_N_IMPL(N, ...) \
  ATB_INTERNAL_TKN_CAT_##N(__VA_ARGS__)
#define ATB_INTERNAL_TKN_CAT_N(N, ...) \
  ATB_INTERNAL_TKN_CAT_N_IMPL(N, __VA_ARGS__)

#define ATB_INTERNAL_TKN_STR(a) #a

#define ATB_INTERNAL_SECOND_ARG(_1, _2, ...) _2
/* Two trailing dummy arguments are appended so that the '...' of
 * ATB_INTERNAL_SECOND_ARG always receives at least one argument, as
 * required by strict C11/C++17 (invoking a variadic macro with no argument
 * for '...' is a constraint violation before C23/C++20). */
#define ATB_INTERNAL_TEST(...) ATB_INTERNAL_SECOND_ARG(__VA_ARGS__, 0, 0)

#define ATB_INTERNAL_PROBE_void ~, 1
#define ATB_INTERNAL_IS_VOID(T) \
  ATB_INTERNAL_TEST(ATB_INTERNAL_TKN_CAT_2(ATB_INTERNAL_PROBE_, T))

/* Empty __VA_ARGS__ detection ***********************************************/

/* Strict C11 and C++17 have neither '__VA_OPT__' (C23/C++20) nor any
 * portable comma-swallowing mechanism, so detecting whether '__VA_ARGS__'
 * is empty requires probing the preprocessor.
 *
 * The probes below are function-like macros expanding to a SINGLE marker
 * token when invoked (i.e. when directly followed by '(').  Expanding to a
 * single token (rather than a comma pair) keeps every intermediate
 * fixed-arity macro invocation valid, whatever the inspected arguments
 * contain.
 *
 * - 'ATB_INTERNAL_PROBE_HEAD <args> ()' expands iff <args> is empty OR
 *   starts with '('.  The leading-'(' case is a false positive, detected
 *   separately by 'ATB_INTERNAL_PROBE_PAREN <args>' which expands iff
 *   <args> starts with '('. */
#define ATB_INTERNAL_PROBE_HEAD(...) ATB_INTERNAL_PROBE_HEAD_EXPANDED
#define ATB_INTERNAL_PROBE_PAREN(...) ATB_INTERNAL_PROBE_PAREN_EXPANDED

/* Detect whether the leading probe of the given arguments expanded.
 *
 * Each detection uses two pasting levels separated by variadic macros:
 * the variadic macros macro-expand their arguments (so the probe fires)
 * and re-parse them (so a comma produced by an expansion splits arguments
 * again), while the '(first, ...)' macros paste the first token of their
 * first argument.  Only the marker token forms a defined macro when pasted.
 *
 * A trailing empty argument is systematically appended so that the '...'
 * of every '(first, ...)' macro always receives at least one argument
 * (strict C11/C++17 conformance). */
#define ATB_INTERNAL_DETECT_HEAD(...) ATB_INTERNAL_DETECT_HEAD_I(__VA_ARGS__, )
#define ATB_INTERNAL_DETECT_HEAD_I(first, ...) \
  ATB_INTERNAL_DETECT_HEAD_II(ATB_INTERNAL_DETECT_HEAD_PASTE_##first)
#define ATB_INTERNAL_DETECT_HEAD_PASTE_ATB_INTERNAL_PROBE_HEAD_EXPANDED \
  ATB_INTERNAL_DETECT_HEAD_MARKER, 1
#define ATB_INTERNAL_DETECT_HEAD_II(...) \
  ATB_INTERNAL_DETECT_HEAD_III(__VA_ARGS__, )
#define ATB_INTERNAL_DETECT_HEAD_III(first, ...) \
  ATB_INTERNAL_TEST(ATB_INTERNAL_DETECT_HEAD_CHK_##first)
#define ATB_INTERNAL_DETECT_HEAD_CHK_ATB_INTERNAL_DETECT_HEAD_MARKER ~, 1

#define ATB_INTERNAL_DETECT_PAREN(...) \
  ATB_INTERNAL_DETECT_PAREN_I(__VA_ARGS__, )
#define ATB_INTERNAL_DETECT_PAREN_I(first, ...) \
  ATB_INTERNAL_DETECT_PAREN_II(ATB_INTERNAL_DETECT_PAREN_PASTE_##first)
#define ATB_INTERNAL_DETECT_PAREN_PASTE_ATB_INTERNAL_PROBE_PAREN_EXPANDED \
  ATB_INTERNAL_DETECT_PAREN_MARKER, 1
#define ATB_INTERNAL_DETECT_PAREN_II(...) \
  ATB_INTERNAL_DETECT_PAREN_III(__VA_ARGS__, )
#define ATB_INTERNAL_DETECT_PAREN_III(first, ...) \
  ATB_INTERNAL_TEST(ATB_INTERNAL_DETECT_PAREN_CHK_##first)
#define ATB_INTERNAL_DETECT_PAREN_CHK_ATB_INTERNAL_DETECT_PAREN_MARKER ~, 1

/* Evaluate to 1 if '__VA_ARGS__' is empty (zero preprocessing tokens), 0
 * otherwise (one or more arguments, whatever their tokens).
 *
 * The HEAD probe cannot distinguish empty arguments from arguments starting
 * with '('; the PAREN probe vetoes that case (such arguments are not
 * empty). */
#define ATB_INTERNAL_IS_EMPTY(...)                                      \
  ATB_INTERNAL_TKN_CAT_2(                                               \
      ATB_INTERNAL_IS_EMPTY_SEL_,                                       \
      ATB_INTERNAL_DETECT_PAREN(ATB_INTERNAL_PROBE_PAREN __VA_ARGS__))( \
      ATB_INTERNAL_DETECT_HEAD(ATB_INTERNAL_PROBE_HEAD __VA_ARGS__()))
#define ATB_INTERNAL_IS_EMPTY_SEL_0(detected) detected
#define ATB_INTERNAL_IS_EMPTY_SEL_1(detected) 0

/* Recover the type of an expression.
 *
 * C23 'typeof' is used when available; older compilers fall back to the
 * GNU '__typeof__' alternate keyword, which GCC and Clang accept even in
 * strict '-std=c11'/'-std=c++17' mode (it is in the implementation
 * namespace, so '-pedantic-errors' does not diagnose it).
 *
 * LIMITATION: pre-C23 this still relies on the GNU/Clang '__typeof__'
 * extension; it is NOT available on compilers lacking it (e.g. MSVC in
 * C11/C17 or C++17 mode). Consequently atb_List_ForEachEntry (the only user)
 * cannot be used there. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#  define ATB_INTERNAL_TYPEOF(x) typeof(x)
#else
#  define ATB_INTERNAL_TYPEOF(x) __typeof__(x)
#endif

/// Consumes the trailing semi-colon terminating a macro invocation whose
/// last element is a function definition (function definitions need no ';').
/// Produces a clear diagnostic when the semi-colon is missing.
#define ATB_INTERNAL_SEMICOLON_NEEDED_HERE \
  static_assert(true, "SEMI-COLON NEEDED HERE")
