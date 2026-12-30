/**
 * \file
 * \brief Stable text representation of error values.
 */
#pragma once

#include "atb/error.h"
#include "atb/export.h"
#include "atb/span/string.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Capacity for "FFFFFFFF:-2147483648" including the terminating null.
#define K_ATB_ERROR_STR_CAPACITY 21u

/**
 * \brief Format eight uppercase hexadecimal category digits, a colon and
 *        a signed decimal code, for example "0000002A:-1".
 * \param[in] err Value to format.
 * \param[out] dest Destination including space for a terminating null.
 * \param[out] written Optional character count excluding the null.
 * \return False for an invalid or short buffer. Outputs are unchanged on
 *         failure.
 */
ATB_PUBLIC bool atb_Error_ToString(struct atb_Error err,
                                   struct atb_StrSpan dest, size_t *written);

/**
 * \brief Parse a complete error string without a terminating null.
 *
 * Hex digits may use either case. The decimal code must be in int32_t range
 * and use no redundant leading zeros, positive sign or negative zero.
 * \param[in] str Input view. Surrounding whitespace is rejected.
 * \param[out] err Parsed value. Left unchanged on failure.
 * \return True on success, false for invalid input or a NULL destination.
 */
ATB_PUBLIC bool atb_Error_FromString(struct atb_StrView str,
                                     struct atb_Error *err);

#if defined(__cplusplus)
}
#endif
