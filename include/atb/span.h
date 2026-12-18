/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "atb/array.h"
#include "atb/compare.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Format string use to introspect any span content
#define K_ATB_FMT_ANYSPAN_RAW "{.data=%p, .size=%zu}"

/// Format string arguments. Must be used with K_ATB_FMT_ANYSPAN_RAW
#define ATB_FMT_VA_ARG_ANYSPAN_RAW(span) (void const *)(span).data, (span).size

/// An invalid span (static initializer)
#define K_ATB_ANYSPAN_INVALID {.data = NULL, .size = 0}

/// Initialize ANY span from a STATIC array (static initializer)
#define atb_AnySpan_From_Array(arr) \
  {                                 \
      .data = (arr),                \
      .size = atb_Array_Size(arr),  \
  }

/// Pointer to the first element of the span
#define atb_AnySpan_Begin(span) ((span).data)

/// Pointer one past the last element of the span (cannot be dereferenced)
#define atb_AnySpan_End(span) (atb_AnySpan_Begin(span) + (span).size)

/// Helper macro to iterate over a span using \a elem ptr \warning \a span is
/// evaluated on each iteration; avoid expressions with side effects
#define atb_AnySpan_ForEach(elem, span)                                   \
  for ((elem) = atb_AnySpan_Begin(span); (elem) != atb_AnySpan_End(span); \
       ++(elem))

typedef enum {
  K_ATB_SPAN_SHRINK_FRONT, /*!< Truncate the BEGIN of the span */
  K_ATB_SPAN_SHRINK_BACK,  /*!< Truncate the END of the span */
} ATB_SPAN_SHRINK_DIR;

/// True whenever the enum value is in its defined range.
static inline bool ATB_SPAN_SHRINK_DIR_IsValid(ATB_SPAN_SHRINK_DIR v) {
  switch (v) {
    case K_ATB_SPAN_SHRINK_FRONT:
    case K_ATB_SPAN_SHRINK_BACK:
      return true;
  }
  return false;
}

/// Options used to configure VIEW_Copy
typedef struct atb_View_Copy_Opt {
  unsigned truncate : 1; /*!< Truncate the input view to fit the dest buffer */
  unsigned overlap : 1;  /*!< Indicate that both view/dest are overlapping */
} atb_View_Copy_Opt_t;

/// Declare a span struct named \a NAME, representing a contiguous, NON-OWNING,
/// range of values of type \a T, and all its associated functions.
/// All functions are declared using \a SPECIFIER as specifiers
///
/// Functions declared are the following:
/// - `_From(ptr, size) -> SPAN`: Create a span from the given ptr/size;
/// - `_IsValid(span) -> bool`: Indicates if the span is VALID;
/// - `_SizeBytes(span) -> size_t`: Returns the number of BYTES of the span;
/// - `_IsOverlapping(span, span) -> bool`: True whenever both spans are
///   overlapping memory-wise ;
/// - `_First(span, n) -> span`: Create a new span containing the firsts N
///   elements of the initial one;
/// - `_Last(span, n) -> span`: Create a new span containing the lasts N
///   elements of the initial one;
/// - `_Shrink(span, n, dir) -> span`: Create a new span corresponding to a
///   shrinked version of the initial span;
/// - `_Slice(span, offset, count) -> span`: Create a new span corresponding to
///   a slice, starting from offset elements of the initial span and containing
///   count elements;
/// - `_Compare(span, span) -> int`: Three-way comparison (lexicographically) of
///   2 spans;
/// - `_[Eq, Ne, Lt, Gt, Le, Ge](span, span) -> bool`: Compare 2 spans;
#define ATB_SPAN_DECLARE(SPECIFIER, NAME, T)                                \
  struct NAME {                                                             \
    T *data;                                                                \
    size_t size;                                                            \
  };                                                                        \
                                                                            \
  SPECIFIER struct NAME NAME##_From(T *begin, size_t size);                 \
  SPECIFIER bool NAME##_IsValid(struct NAME span);                          \
  SPECIFIER size_t NAME##_SizeBytes(struct NAME span);                      \
  SPECIFIER bool NAME##_IsOverlapping(struct NAME span, struct NAME other); \
  SPECIFIER struct NAME NAME##_First(struct NAME span, size_t n);           \
  SPECIFIER struct NAME NAME##_Last(struct NAME span, size_t n);            \
  SPECIFIER struct NAME NAME##_Shrink(struct NAME span, size_t n,           \
                                      ATB_SPAN_SHRINK_DIR dir);             \
  SPECIFIER struct NAME NAME##_Slice(struct NAME span, size_t begin,        \
                                     size_t count);                         \
  SPECIFIER atb_Cmp_t NAME##_Compare(struct NAME lhs, struct NAME rhs);     \
  ATB_CMP_DECLARE_ALL(SPECIFIER, NAME##_, struct NAME)

/// Define all functions associated to a span-like struct named \a NAME (struct
/// needs to be defined beforehands), representing a contiguous, NON-OWNING,
/// range of values of type \a T. All functions are defined using \a SPECIFIER
/// as specifiers.
/// In order to compare 2 spans, user must provide a custom element comparator
/// \a ELEM_CMP(a, b) returning a three-way int / atb_Cmp_t (<0, 0, >0)
///
/// Functions defined are the following:
/// - `_From(ptr, size) -> SPAN`: Create a span from the given ptr/size;
/// - `_IsValid(span) -> bool`: Indicates if the span is VALID;
/// - `_SizeBytes(span) -> size_t`: Returns the number of BYTES of the span;
/// - `_IsOverlapping(span, span) -> bool`: True whenever both spans are
///   overlapping memory-wise ;
/// - `_First(span, n) -> span`: Create a new span containing the firsts N
///   elements of the initial one;
/// - `_Last(span, n) -> span`: Create a new span containing the lasts N
///   elements of the initial one;
/// - `_Shrink(span, n, dir) -> span`: Create a new span corresponding to a
///   shrinked version of the initial span;
/// - `_Slice(span, offset, count) -> span`: Create a new span corresponding to
///   a slice, starting from offset elements of the initial span and containing
///   count elements;
/// - `_Compare(span, span) -> int`: Three-way comparison (lexicographically) of
///   2 spans;
/// - `_[Eq, Ne, Lt, Gt, Le, Ge](span, span) -> bool`: Compare 2 spans;
#define ATB_SPAN_DEFINE_EXT(SPECIFIER, NAME, T, ELEM_CMP)                    \
  SPECIFIER struct NAME NAME##_From(T *other, size_t size) {                 \
    struct NAME s;                                                           \
    s.data = other;                                                          \
    s.size = size;                                                           \
    return s;                                                                \
  }                                                                          \
                                                                             \
  SPECIFIER bool NAME##_IsValid(struct NAME span) {                          \
    return span.data != NULL;                                                \
  }                                                                          \
                                                                             \
  SPECIFIER size_t NAME##_SizeBytes(struct NAME span) {                      \
    assert(NAME##_IsValid(span));                                            \
    return span.size * sizeof(*span.data);                                   \
  }                                                                          \
                                                                             \
  SPECIFIER bool NAME##_IsOverlapping(struct NAME lhs, struct NAME rhs) {    \
    assert(NAME##_IsValid(lhs));                                             \
    assert(NAME##_IsValid(rhs));                                             \
                                                                             \
    if ((lhs.size == 0u) || (rhs.size == 0u)) {                              \
      return false;                                                          \
    }                                                                        \
                                                                             \
    uintptr_t const lhs_begin =                                              \
        (uintptr_t)(void const *)atb_AnySpan_Begin(lhs);                     \
    uintptr_t const lhs_end = (uintptr_t)(void const *)atb_AnySpan_End(lhs); \
    uintptr_t const rhs_begin =                                              \
        (uintptr_t)(void const *)atb_AnySpan_Begin(rhs);                     \
    uintptr_t const rhs_end = (uintptr_t)(void const *)atb_AnySpan_End(rhs); \
                                                                             \
    return (lhs_begin < rhs_end) && (rhs_begin < lhs_end);                   \
  }                                                                          \
                                                                             \
  SPECIFIER struct NAME NAME##_First(struct NAME span, size_t n) {           \
    assert(NAME##_IsValid(span));                                            \
                                                                             \
    n = (n > span.size ? span.size : n);                                     \
    span.size = n;                                                           \
    return span;                                                             \
  }                                                                          \
                                                                             \
  SPECIFIER struct NAME NAME##_Last(struct NAME span, size_t n) {            \
    assert(NAME##_IsValid(span));                                            \
                                                                             \
    n = (n > span.size ? span.size : n);                                     \
    span.data += (span.size - n);                                            \
    span.size = n;                                                           \
    return span;                                                             \
  }                                                                          \
                                                                             \
  SPECIFIER struct NAME NAME##_Shrink(struct NAME span, size_t n,            \
                                      ATB_SPAN_SHRINK_DIR dir) {             \
    assert(NAME##_IsValid(span));                                            \
    assert(ATB_SPAN_SHRINK_DIR_IsValid(dir));                                \
                                                                             \
    n = (n > span.size ? span.size : n);                                     \
    span.size -= n;                                                          \
    if (dir == K_ATB_SPAN_SHRINK_FRONT) {                                    \
      span.data += n;                                                        \
    }                                                                        \
                                                                             \
    return span;                                                             \
  }                                                                          \
                                                                             \
  SPECIFIER struct NAME NAME##_Slice(struct NAME span, size_t offset,        \
                                     size_t count) {                         \
    assert(NAME##_IsValid(span));                                            \
                                                                             \
    span = NAME##_Shrink(span, offset, K_ATB_SPAN_SHRINK_FRONT);             \
    span.size = (count > span.size ? span.size : count);                     \
    return span;                                                             \
  }                                                                          \
                                                                             \
  SPECIFIER atb_Cmp_t NAME##_Compare(struct NAME lhs, struct NAME rhs) {     \
    assert(NAME##_IsValid(lhs));                                             \
    assert(NAME##_IsValid(rhs));                                             \
                                                                             \
    size_t const min_size = (lhs.size < rhs.size) ? lhs.size : rhs.size;     \
    for (size_t i = 0u; i < min_size; ++i) {                                 \
      atb_Cmp_t const cmp =                                                  \
          atb_Cmp_FromInt((int)ELEM_CMP(lhs.data[i], rhs.data[i]));          \
      if (cmp != K_ATB_CMP_EQUAL) {                                          \
        return cmp;                                                          \
      }                                                                      \
    }                                                                        \
    return ATB_CMP_PRIM(lhs.size, rhs.size);                                 \
  }                                                                          \
                                                                             \
  ATB_CMP_DEFINE_ALL_FROM_COMPARE(SPECIFIER, NAME##_, struct NAME)

/// Define all span functions for scalar types using ATB_CMP_PRIM as comparator
#define ATB_SPAN_DEFINE(SPECIFIER, NAME, T) \
  ATB_SPAN_DEFINE_EXT(SPECIFIER, NAME, T, ATB_CMP_PRIM)

/// Declare a PAIR of struct corresponding to a span (modifiable) and a view
/// (constant) (respectively named \a SPAN and \a VIEW), representing a
/// contiguous, NON-OWNING, range of values of type \a T, and all their
/// associated functions. All functions are declared using \a SPECIFIER as
/// specifiers
///
/// \pre struct NAME has been defined beforehands
///
/// Functions declared for EACH structs individually (i.e. SPAN and VIEW):
/// - `_From(ptr, size) -> span`: Create a span from the given ptr/size;
/// - `_IsValid(span) -> bool`: Indicates if the span is VALID;
/// - `_SizeBytes(span) -> size_t`: Returns the number of BYTES of the span;
/// - `_IsOverlapping(span, span) -> bool`: True whenever both spans are
///   overlapping memory-wise ;
/// - `_First(span, n) -> span`: Create a new span containing the firsts N
///   elements of the initial one;
/// - `_Last(span, n) -> span`: Create a new span containing the lasts N
///   elements of the initial one;
/// - `_Shrink(span, n, dir) -> span`: Create a new span corresponding to a
///   shrinked version of the initial span;
/// - `_Slice(span, offset, count) -> span`: Create a new span corresponding to
///   a slice, starting from offset elements of the initial span and containing
///   count elements;
/// - `_Compare(span, span) -> int`: Three-way comparison (lexicographically) of
///   2 spans;
/// - `_[Eq, Ne, Lt, Gt, Le, Ge](span, span) -> bool`: Compare 2 spans;
///
/// Functions declared only for SPAN ONLY:
/// - `_Fill(span, value) -> void`: Fill the span with copy of value;
///
/// Functions declared only for VIEW ONLY:
/// - `_From_Span(span) -> view`: Create a view from given span;
/// - `_Copy(view, dest, opt, remaining) -> bool`: Copy elements of view
///   into dest. If succeeded (returned true), remaining is set to the remaining
///   space inside the destination span;
#define ATB_SPAN_VIEW_DECLARE(SPECIFIER, SPAN, VIEW, T)               \
  ATB_SPAN_DECLARE(SPECIFIER, SPAN, T);                               \
  SPECIFIER void SPAN##_Fill(struct SPAN span, T const *const value); \
  ATB_SPAN_DECLARE(SPECIFIER, VIEW, const T);                         \
  SPECIFIER struct VIEW VIEW##_From_Span(struct SPAN span);           \
  SPECIFIER bool VIEW##_Copy(struct VIEW view, struct SPAN dest,      \
                             atb_View_Copy_Opt_t opt,                 \
                             struct SPAN *const remaining)

/// Define a PAIR of struct corresponding to a span (modifiable) and a view
/// (constant) (respectively named \a SPAN and \a VIEW), representing a
/// contiguous, NON-OWNING, range of values of type \a T, and all their
/// associated functions. All functions are declared using \a SPECIFIER as
/// specifiers
///
/// Functions defined for EACH structs individually (i.e. SPAN and VIEW):
/// - `_From(ptr, size) -> span`: Create a span from the given ptr/size;
/// - `_IsValid(span) -> bool`: Indicates if the span is VALID;
/// - `_SizeBytes(span) -> size_t`: Returns the number of BYTES of the span;
/// - `_IsOverlapping(span, span) -> bool`: True whenever both spans are
///   overlapping memory-wise ;
/// - `_First(span, n) -> span`: Create a new span containing the firsts N
///   elements of the initial one;
/// - `_Last(span, n) -> span`: Create a new span containing the lasts N
///   elements of the initial one;
/// - `_Shrink(span, n, dir) -> span`: Create a new span corresponding to a
///   shrinked version of the initial span;
/// - `_Slice(span, offset, count) -> span`: Create a new span corresponding to
///   a slice, starting from offset elements of the initial span and containing
///   count elements;
/// - `_Compare(span, span) -> int`: Three-way comparison (lexicographically) of
///   2 spans;
/// - `_[Eq, Ne, Lt, Gt, Le, Ge](span, span) -> bool`: Compare 2 spans;
///
/// Functions defined only for SPAN ONLY:
/// - `_Fill(span, value) -> void`: Fill the span with copy of value;
///
/// Functions defined for VIEW ONLY:
/// - `_From_Span(span) -> view`: Create a view from given span;
/// - `_Copy(view, dest, opt, remaining) -> bool`: Copy elements of view
///   into dest. If succeeded (returned true), remaining is set to the remaining
///   space inside the destination span;
#define ATB_SPAN_VIEW_DEFINE_EXT(SPECIFIER, SPAN, VIEW, T, ELEM_CMP)      \
  ATB_SPAN_DEFINE_EXT(SPECIFIER, SPAN, T, ELEM_CMP);                      \
                                                                          \
  SPECIFIER void SPAN##_Fill(struct SPAN span, T const *const v) {        \
    assert(SPAN##_IsValid(span));                                         \
    assert(v != NULL);                                                    \
                                                                          \
    T const copy = *v;                                                    \
    T *elem = NULL;                                                       \
    atb_AnySpan_ForEach(elem, span) { *elem = copy; }                     \
  }                                                                       \
                                                                          \
  ATB_SPAN_DEFINE_EXT(SPECIFIER, VIEW, const T, ELEM_CMP);                \
                                                                          \
  SPECIFIER struct VIEW VIEW##_From_Span(struct SPAN span) {              \
    struct VIEW v;                                                        \
    v.data = span.data;                                                   \
    v.size = span.size;                                                   \
    return v;                                                             \
  }                                                                       \
                                                                          \
  SPECIFIER bool VIEW##_Copy(struct VIEW view, struct SPAN dest,          \
                             atb_View_Copy_Opt_t opt,                     \
                             struct SPAN *const remaining) {              \
    assert(VIEW##_IsValid(view));                                         \
    assert(SPAN##_IsValid(dest));                                         \
    assert(remaining != NULL);                                            \
                                                                          \
    if (opt.truncate) {                                                   \
      view = VIEW##_First(view, dest.size);                               \
    } else if (view.size > dest.size) {                                   \
      return false;                                                       \
    }                                                                     \
                                                                          \
    if (view.size > 0u) {                                                 \
      if (opt.overlap) {                                                  \
        memmove(dest.data, view.data, VIEW##_SizeBytes(view));            \
      } else {                                                            \
        assert(!VIEW##_IsOverlapping(view, VIEW##_From_Span(dest)));      \
        memcpy(dest.data, view.data, VIEW##_SizeBytes(view));             \
      }                                                                   \
    }                                                                     \
                                                                          \
    *remaining = SPAN##_Shrink(dest, view.size, K_ATB_SPAN_SHRINK_FRONT); \
    return true;                                                          \
  }                                                                       \
                                                                          \
  static_assert(true, "SEMI-COLON NEEDED HERE")

#define ATB_SPAN_VIEW_DEFINE(SPECIFIER, SPAN, VIEW, T) \
  ATB_SPAN_VIEW_DEFINE_EXT(SPECIFIER, SPAN, VIEW, T, ATB_CMP_PRIM)

#if defined(__cplusplus)
}
#endif
