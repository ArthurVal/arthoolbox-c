#pragma once

#include "internal/macro.h"

/**
 *  \return The size of the given __VA_ARGS__ (up to 200 tokens)
 *
 *  \note The empty __VA_ARGS__ case is detected with
 *        ATB_INTERNAL_IS_EMPTY (strict C11/C++17 have no '__VA_OPT__'), and
 *        the argument counting itself does not rely on the GNU
 *        ', ##__VA_ARGS__' comma-swallowing extension.
 */
#define ATB_VA_ARGN(...)                                      \
  ATB_INTERNAL_TKN_CAT_2(ATB_INTERNAL_VA_ARGN_SEL_,           \
                         ATB_INTERNAL_IS_EMPTY(__VA_ARGS__))( \
      ATB_INTERNAL_ARGN(_, __VA_ARGS__, ATB_INTERNAL_ARGN_200))

/* 'ATB_INTERNAL_IS_EMPTY' evaluates to 1 when __VA_ARGS__ is empty: the
 * counted value is then discarded and 0 is returned.  Otherwise (0) the
 * counted value is returned.  Without comma-swallowing, counting an empty
 * __VA_ARGS__ yields 1 (the empty argument left between the commas), which
 * is why the empty case must be overridden. */
#define ATB_INTERNAL_VA_ARGN_SEL_0(count) count
#define ATB_INTERNAL_VA_ARGN_SEL_1(count) 0

/**
 *  \brief Create a token by concatenating the given args AFTER evaluation (up
 *         to 10 tokens)
 */
#define ATB_TKN_CAT(...) \
  ATB_INTERNAL_TKN_CAT_N(ATB_VA_ARGN(__VA_ARGS__), __VA_ARGS__)

/**
 *  \brief Stringify a token AFTER evaluation
 */
#define ATB_TKN_STR(a) ATB_INTERNAL_TKN_STR(a)

/**
 *  \brief Evaluate to 1 if the T is 'void', 0 otherwise.
 *
 *  \note This doesn't work if T is either 'void *' or 'void const *'.
 *        In this case, use a typedef `typedef void * void_ptr`.
 */
#define ATB_IS_VOID(T) ATB_INTERNAL_IS_VOID(T)
