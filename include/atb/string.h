#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "atb/error.h"
#include "atb/export.h"
#include "atb/span/string.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Integer radix/base constants for string formatting and parsing.
 *
 * \note Any integer value in [2, 36] is accepted by formatting and parsing
 *       functions; K_ATB_INT_AUTO (0) enables prefix auto-detection when
 *       parsing (and defaults to decimal when formatting).
 */
typedef enum {
  K_ATB_INT_AUTO = 0, /*!< Auto-detect base prefix (0x, 0b, 0o, 0) on parse */
  K_ATB_INT_BIN = 2,  /*!< Binary (base 2) */
  K_ATB_INT_OCT = 8,  /*!< Octal (base 8) */
  K_ATB_INT_DEC = 10, /*!< Decimal (base 10) */
  K_ATB_INT_HEX = 16, /*!< Hexadecimal (base 16) */
} ATB_INT_BASE;

/*****************************************************************************/
/*                             BASE DETECTION                                */
/*****************************************************************************/

/**
 * \brief Deduce the integer base from a string prefix.
 *
 * Recognized prefixes (after an optional leading '+' or '-'):
 * - `"0x"` or `"0X"`: K_ATB_INT_HEX (consumes 2 chars)
 * - `"0b"` or `"0B"`: K_ATB_INT_BIN (consumes 2 chars)
 * - `"0o"` or `"0O"`: K_ATB_INT_OCT (consumes 2 chars)
 * - `"0"` followed by another ASCII digit: K_ATB_INT_OCT (consumes 1 char)
 * - Any other ASCII digit (including standalone `"0"`): K_ATB_INT_DEC
 *   (consumes 0 chars)
 *
 * \note A leading `'+'` or `'-'` is validated (must be followed by a digit)
 *       and preserved at the front of \a remaining so subsequent signed
 *       parsing sees the sign.
 *
 * \param[in] str Input string view to inspect.
 * \param[out] base Deduced integer base.
 * \param[out] remaining Optional. View of \a str with any base prefix stripped
 *                       (sign preserved if present).
 * \param[out] err Optional. Error set on failure:
 *                 - K_ATB_ERROR_GENERIC_INVALID_ARGUMENT: \a str is empty.
 *                 - K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN: \a str does not
 *                   start with a valid sign + digit sequence.
 *
 * \return bool True on success. False on failure, leaving \a base and
 *              \a remaining untouched.
 *
 * \pre atb_StrView_IsValid(str)
 * \pre base != NULL
 */
ATB_PUBLIC bool atb_String_GetIntBase(struct atb_StrView str,
                                      ATB_INT_BASE *const base,
                                      struct atb_StrView *const remaining,
                                      struct atb_Error *const err);

/*****************************************************************************/
/*                          INTEGER -> STRING                                */
/*****************************************************************************/

/**@{*/
/**
 * \brief Compute the exact number of characters needed to format \a value in
 *        the given \a base (without any null terminator).
 *
 * \param[in] value Integer value to measure.
 * \param[in] base Radix in [2, 36], or K_ATB_INT_AUTO (treated as base 10).
 *
 * \return size_t Number of characters required (always >= 1).
 *
 * \note A leading `'-'` is counted only when \a value < 0 and \a base is
 *       K_ATB_INT_DEC (or K_ATB_INT_AUTO). Non-decimal bases format the
 *       two's-complement unsigned bit pattern.
 *
 * \pre (base == K_ATB_INT_AUTO) || ((2 <= base) && (base <= 36))
 */
ATB_PUBLIC size_t atb_String_IntWidth_u(uintmax_t value, int base);
ATB_PUBLIC size_t atb_String_IntWidth_i(intmax_t value, int base);
/**@}*/

/**@{*/
/**
 * \brief Format \a value into \a dest in the given \a base (no null
 * terminator).
 *
 * \param[in] value Integer value to format.
 * \param[in] base Radix in [2, 36], or K_ATB_INT_AUTO (treated as base 10).
 * \param[in] dest Destination buffer span.
 * \param[out] remaining Optional. Set to the unused tail of \a dest after
 *                       writing the formatted digits.
 * \param[out] err Optional. Error set on failure:
 *                 - K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE: \a dest.size is
 *                   smaller than atb_String_IntWidth_[u|i](value, base).
 *
 * \return bool True on success. False on failure, leaving \a dest and
 *              \a remaining untouched.
 *
 * \important Negative signs are emitted ONLY for base 10 (K_ATB_INT_DEC /
 *            K_ATB_INT_AUTO). Other bases emit the unsigned two's-complement
 *            bit pattern, which \c atb_String_ToInt_i cannot parse back (see
 *            its documentation): use \c atb_String_ToInt_u for those.
 *
 * \pre atb_StrSpan_IsValid(dest)
 * \pre (base == K_ATB_INT_AUTO) || ((2 <= base) && (base <= 36))
 */
ATB_PUBLIC bool atb_String_FromInt_u(uintmax_t value, int base,
                                     struct atb_StrSpan dest,
                                     struct atb_StrSpan *const remaining,
                                     struct atb_Error *const err);

ATB_PUBLIC bool atb_String_FromInt_i(intmax_t value, int base,
                                     struct atb_StrSpan dest,
                                     struct atb_StrSpan *const remaining,
                                     struct atb_Error *const err);
/**@}*/

/*****************************************************************************/
/*                          STRING -> INTEGER                                */
/*****************************************************************************/

/**@{*/
/**
 * \brief Parse an integer from \a str in the given \a base.
 *
 * Parsing rules:
 * - No leading whitespace is skipped.
 * - Optional leading `'+'` (and `'-'` for signed \c ToInt_i) is accepted.
 * - When \a base is K_ATB_INT_AUTO (0), the base prefix (`0x`, `0b`, `0o`,
 *   or leading `0`) is auto-detected and consumed.
 * - When \a base is explicit (in [2, 36]), digits are parsed directly in that
 *   radix without stripping `0x`/`0b`/`0o` prefixes.
 *
 * \warning Signed non-decimal round-trip asymmetry (applies to
 *          \c atb_String_ToInt_i): in bases other than K_ATB_INT_DEC /
 *          K_ATB_INT_AUTO, \c atb_String_FromInt_i formats negative values as
 *          their two's-complement unsigned bit pattern (e.g. -1 becomes
 *          "FFFFFFFFFFFFFFFF" in hexadecimal). \c atb_String_ToInt_i does
 *          NOT accept such patterns: they denote magnitudes greater than
 *          INTMAX_MAX and fail with K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE.
 *          Use \c atb_String_ToInt_u to parse them back (bit-casting the
 *          result to intmax_t restores the original negative value). This
 *          recovery ASSUMES a two's-complement intmax_t: the representation
 *          is mandated since C23 / C++20 and universal on supported targets,
 *          but in C the out-of-range unsigned->signed conversion remains
 *          implementation-defined. Strictly portable code should compare
 *          against (uintmax_t)original instead, which is well-defined. A
 *          signed FromInt_i/ToInt_i round-trip is therefore only guaranteed
 *          in decimal, where the leading `'-'` is both emitted and parsed.
 *
 * \param[in] str Input string view to parse.
 * \param[in] base Radix in [2, 36], or K_ATB_INT_AUTO (0) for auto-detection.
 * \param[out] value Parsed integer value on success.
 * \param[out] remaining Optional.
 *                       - When non-NULL: set to the unconsumed suffix of \a str
 *                         starting at the first character that is not a valid
 *                         digit in \a base.
 *                       - When NULL: the entire \a str must be consumed; any
 *                         trailing non-digit character fails with
 *                         K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN.
 * \param[out] err Optional. Error set on failure:
 *                 - K_ATB_ERROR_GENERIC_INVALID_ARGUMENT: \a str is empty.
 *                 - K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN: no valid digits
 *                   found, or trailing characters exist when \a remaining is
 *                   NULL.
 *                 - K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE: parsed magnitude
 *                   overflows uintmax_t / intmax_t.
 *
 * \return bool True on success. False on failure, leaving \a value and
 *              \a remaining untouched.
 *
 * \pre atb_StrView_IsValid(str)
 * \pre value != NULL
 * \pre (base == K_ATB_INT_AUTO) || ((2 <= base) && (base <= 36))
 */
ATB_PUBLIC bool atb_String_ToInt_u(struct atb_StrView str, int base,
                                   uintmax_t *const value,
                                   struct atb_StrView *const remaining,
                                   struct atb_Error *const err);

ATB_PUBLIC bool atb_String_ToInt_i(struct atb_StrView str, int base,
                                   intmax_t *const value,
                                   struct atb_StrView *const remaining,
                                   struct atb_Error *const err);
/**@}*/

/*****************************************************************************/
/*                         CURSOR APPEND HELPERS                             */
/*****************************************************************************/

/**
 * \brief Copy \a view into \a *cursor and advance \a *cursor past the written
 *        bytes.
 *
 * \param[inout] cursor Destination span cursor; shrunk from the front on
 *                      success.
 * \param[in] view Source string view to append.
 * \param[out] err Optional. Set to K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE if
 *                 \a cursor->size < \a view.size.
 *
 * \return bool True on success. False if \a cursor is too small (leaving
 *              \a *cursor untouched).
 *
 * \pre cursor != NULL && atb_StrSpan_IsValid(*cursor)
 * \pre atb_StrView_IsValid(view)
 */
ATB_PUBLIC bool atb_String_AppendView(struct atb_StrSpan *const cursor,
                                      struct atb_StrView view,
                                      struct atb_Error *const err);

/**
 * \brief Append a single character \a ch into \a *cursor and advance
 *        \a *cursor by 1 byte.
 *
 * \param[inout] cursor Destination span cursor; shrunk from the front on
 *                      success.
 * \param[in] ch Character to write.
 * \param[out] err Optional. Set to K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE if
 *                 \a cursor->size == 0.
 *
 * \return bool True on success. False if \a cursor is empty.
 *
 * \pre cursor != NULL && atb_StrSpan_IsValid(*cursor)
 */
ATB_PUBLIC bool atb_String_AppendChar(struct atb_StrSpan *const cursor, char ch,
                                      struct atb_Error *const err);

/**@{*/
/**
 * \brief Format \a value into \a *cursor and advance \a *cursor past the
 *        written characters.
 *
 * \param[inout] cursor Destination span cursor; shrunk from the front on
 *                      success.
 * \param[in] value Integer value to format.
 * \param[in] base Radix in [2, 36], or K_ATB_INT_AUTO (treated as base 10).
 * \param[out] err Optional. Set to K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE if
 *                 \a cursor is too small.
 *
 * \return bool True on success. False on failure (leaving \a *cursor
 *              untouched).
 *
 * \pre cursor != NULL && atb_StrSpan_IsValid(*cursor)
 * \pre (base == K_ATB_INT_AUTO) || ((2 <= base) && (base <= 36))
 */
ATB_PUBLIC bool atb_String_AppendInt_u(struct atb_StrSpan *const cursor,
                                       uintmax_t value, int base,
                                       struct atb_Error *const err);

ATB_PUBLIC bool atb_String_AppendInt_i(struct atb_StrSpan *const cursor,
                                       intmax_t value, int base,
                                       struct atb_Error *const err);
/**@}*/

#if defined(__cplusplus)
}
#endif
