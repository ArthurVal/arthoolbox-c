#include "atb/string.h"

#include <assert.h>
#include <limits.h>

#include "atb/ints.h"

static const struct atb_StrView m_digits =
    atb_StrView_From_StrLiteral_INIT("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ");

// clang-format off
/* 256-entry ASCII -> digit value lookup table (0..35 valid, 0xFF invalid) */
#define XX 0xFFu
static const uint8_t m_digit_val[256] = {
    /* 0x00..0x2F */
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    /* 0x30..0x39: '0'..'9' */
    0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
    /* 0x3A..0x40 */
    XX, XX, XX, XX, XX, XX, XX,
    /* 0x41..0x5A: 'A'..'Z' */
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    /* 0x5B..0x60 */
    XX, XX, XX, XX, XX, XX,
    /* 0x61..0x7A: 'a'..'z' */
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    /* 0x7B..0xFF */
    XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
};
#undef XX
// clang-format on

static bool IntBase_IsValid(int base) {
  return (base == K_ATB_INT_AUTO) ||
         ((2 <= base) && ((size_t)base <= m_digits.size));
}

static bool IntBase_ResolveFormat(int base, size_t *const radix) {
  /* Runtime check (not assert-only): an invalid base previously caused
   * infinite loops / out-of-bounds writes in release (NDEBUG) builds. */
  if (!IntBase_IsValid(base)) {
    return false;
  }
  *radix = (base == K_ATB_INT_AUTO) ? (size_t)K_ATB_INT_DEC : (size_t)base;
  return true;
}

static bool Char_IsAsciiDigit(char ch) {
  return m_digit_val[(unsigned char)ch] < 10u;
}

static uintmax_t Int_ToUnsignedRepr_i(intmax_t value, size_t radix,
                                      bool *const has_minus) {
  if ((value < 0) && (radix == (size_t)K_ATB_INT_DEC)) {
    *has_minus = true;
    return UINTMAX_C(0) - (uintmax_t)value; /* Well-defined for INTMAX_MIN */
  }

  *has_minus = false;
  return (uintmax_t)value;
}

static void String_WriteInt_u(uintmax_t value, struct atb_StrView digits,
                              struct atb_StrSpan dest) {
  char *d_byte = atb_AnySpan_End(dest);

  /* Fast-ish 64-bit loop down to 32-bit range, then 32-bit loop */
  while (value > UINT32_MAX) {
    *(--d_byte) = digits.data[value % digits.size];
    value /= digits.size;
  }

  uint32_t val32 = (uint32_t)value;
  uint32_t radix32 = (uint32_t)digits.size;
  do {
    *(--d_byte) = digits.data[val32 % radix32];
    val32 /= radix32;
  } while (val32 != 0u);
}

/*****************************************************************************/
/*                             BASE DETECTION                                */
/*****************************************************************************/

static bool String_DetectBaseUnsigned(struct atb_StrView digits,
                                      ATB_INT_BASE *const base,
                                      size_t *const prefix_len) {
  if ((digits.size == 0u) || !Char_IsAsciiDigit(digits.data[0])) {
    return false;
  }

  *base = K_ATB_INT_DEC;
  *prefix_len = 0u;

  if ((digits.data[0] == '0') && (digits.size > 1u)) {
    char next = digits.data[1];
    if (Char_IsAsciiDigit(next)) {
      *base = K_ATB_INT_OCT;
      *prefix_len = 1u;
    } else {
      switch (next) {
        case 'x':
        case 'X':
          *base = K_ATB_INT_HEX;
          *prefix_len = 2u;
          break;

        case 'b':
        case 'B':
          *base = K_ATB_INT_BIN;
          *prefix_len = 2u;
          break;

        case 'o':
        case 'O':
          *base = K_ATB_INT_OCT;
          *prefix_len = 2u;
          break;

        default:
          break;
      }
    }
  }

  return true;
}

bool atb_String_GetIntBase(struct atb_StrView str, ATB_INT_BASE *const base,
                           struct atb_StrView *const remaining,
                           struct atb_Error *const err) {
  assert(atb_StrView_IsValid(str));
  assert(base != NULL);

  if (str.size == 0u) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  bool has_sign = (str.data[0] == '-') || (str.data[0] == '+');
  size_t sign_len = has_sign ? 1u : 0u;
  struct atb_StrView unsigned_part =
      atb_StrView_Shrink(str, sign_len, K_ATB_SPAN_SHRINK_FRONT);

  ATB_INT_BASE detected = K_ATB_INT_DEC;
  size_t prefix_len = 0u;
  if (!String_DetectBaseUnsigned(unsigned_part, &detected, &prefix_len)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
    return false;
  }

  *base = detected;
  if (remaining != NULL) {
    size_t strip_len = (prefix_len > 0u) ? (sign_len + prefix_len) : 0u;
    *remaining = atb_StrView_Shrink(str, strip_len, K_ATB_SPAN_SHRINK_FRONT);
  }

  return true;
}

/*****************************************************************************/
/*                          INTEGER -> STRING                                */
/*****************************************************************************/

size_t atb_String_IntWidth_u(uintmax_t value, int base) {
  size_t radix = 0u;
  if (!IntBase_ResolveFormat(base, &radix)) {
    return 0u; /* Invalid base; the width is always >= 1 for valid inputs */
  }
  size_t width = 1u;

  while ((value /= radix) != 0u) {
    width++;
  }

  return width;
}

size_t atb_String_IntWidth_i(intmax_t value, int base) {
  size_t radix = 0u;
  if (!IntBase_ResolveFormat(base, &radix)) {
    return 0u; /* Invalid base; the width is always >= 1 for valid inputs */
  }
  bool has_minus = false;
  uintmax_t unsigned_value = Int_ToUnsignedRepr_i(value, radix, &has_minus);

  return (has_minus ? 1u : 0u) +
         atb_String_IntWidth_u(unsigned_value, (int)radix);
}

bool atb_String_FromInt_u(uintmax_t value, int base, struct atb_StrSpan dest,
                          struct atb_StrSpan *const remaining,
                          struct atb_Error *const err) {
  assert(atb_StrSpan_IsValid(dest));
  size_t radix = 0u;
  if (!IntBase_ResolveFormat(base, &radix)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  size_t width = atb_String_IntWidth_u(value, (int)radix);
  if (width > dest.size) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
    return false;
  }

  String_WriteInt_u(value, atb_StrView_First(m_digits, radix),
                    atb_StrSpan_First(dest, width));

  if (remaining != NULL) {
    *remaining = atb_StrSpan_Shrink(dest, width, K_ATB_SPAN_SHRINK_FRONT);
  }

  return true;
}

bool atb_String_FromInt_i(intmax_t value, int base, struct atb_StrSpan dest,
                          struct atb_StrSpan *const remaining,
                          struct atb_Error *const err) {
  assert(atb_StrSpan_IsValid(dest));
  size_t radix = 0u;
  if (!IntBase_ResolveFormat(base, &radix)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  bool has_minus = false;
  uintmax_t unsigned_value = Int_ToUnsignedRepr_i(value, radix, &has_minus);
  size_t width =
      (has_minus ? 1u : 0u) + atb_String_IntWidth_u(unsigned_value, (int)radix);

  if (width > dest.size) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
    return false;
  }

  if (remaining != NULL) {
    *remaining = atb_StrSpan_Shrink(dest, width, K_ATB_SPAN_SHRINK_FRONT);
  }

  struct atb_StrSpan write_span = atb_StrSpan_First(dest, width);
  if (has_minus) {
    *write_span.data++ = '-';
    write_span.size -= 1u;
  }

  String_WriteInt_u(unsigned_value, atb_StrView_First(m_digits, radix),
                    write_span);
  return true;
}

/*****************************************************************************/
/*                          STRING -> INTEGER                                */
/*****************************************************************************/

static bool String_ParseDigits_u(struct atb_StrView digits, uint8_t radix,
                                 uintmax_t *const out_value,
                                 struct atb_StrView *const remaining,
                                 struct atb_Error *const err) {
  if ((digits.size == 0u) ||
      (m_digit_val[(unsigned char)digits.data[0]] >= radix)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
    return false;
  }

  uintmax_t acc = 0;
  size_t idx = 0;

  for (; idx < digits.size; ++idx) {
    uint8_t d = m_digit_val[(unsigned char)digits.data[idx]];
    if (d >= radix) {
      break;
    }

    if (acc > (UINTMAX_MAX - (uintmax_t)d) / (uintmax_t)radix) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
      return false;
    }
    acc = (acc * (uintmax_t)radix) + (uintmax_t)d;
  }

  struct atb_StrView tail =
      atb_StrView_Shrink(digits, idx, K_ATB_SPAN_SHRINK_FRONT);

  if ((remaining == NULL) && (tail.size != 0u)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
    return false;
  }

  *out_value = acc;
  if (remaining != NULL) {
    *remaining = tail;
  }

  return true;
}

bool atb_String_ToInt_u(struct atb_StrView str, int base,
                        uintmax_t *const value,
                        struct atb_StrView *const remaining,
                        struct atb_Error *const err) {
  assert(atb_StrView_IsValid(str));
  assert(value != NULL);

  if (str.size == 0u) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  /* Runtime check (not assert-only): an invalid base is rejected with
   * INVALID_ARGUMENT instead of being silently used in release builds. */
  if (!IntBase_IsValid(base)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  if (str.data[0] == '-') {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
    return false;
  }

  struct atb_StrView digits = str;
  if (digits.data[0] == '+') {
    digits = atb_StrView_Shrink(digits, 1u, K_ATB_SPAN_SHRINK_FRONT);
  }

  uint8_t radix = (uint8_t)base;
  if (base == K_ATB_INT_AUTO) {
    ATB_INT_BASE detected = K_ATB_INT_DEC;
    size_t prefix_len = 0u;
    if (!String_DetectBaseUnsigned(digits, &detected, &prefix_len)) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
      return false;
    }
    radix = (uint8_t)detected;
    digits = atb_StrView_Shrink(digits, prefix_len, K_ATB_SPAN_SHRINK_FRONT);
  }

  return String_ParseDigits_u(digits, radix, value, remaining, err);
}

bool atb_String_ToInt_i(struct atb_StrView str, int base, intmax_t *const value,
                        struct atb_StrView *const remaining,
                        struct atb_Error *const err) {
  assert(atb_StrView_IsValid(str));
  assert(value != NULL);

  if (str.size == 0u) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  /* Runtime check (not assert-only): an invalid base is rejected with
   * INVALID_ARGUMENT instead of being silently used in release builds. */
  if (!IntBase_IsValid(base)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  bool is_negative = (str.data[0] == '-');
  struct atb_StrView digits = str;
  if (is_negative || (digits.data[0] == '+')) {
    digits = atb_StrView_Shrink(digits, 1u, K_ATB_SPAN_SHRINK_FRONT);
  }

  uint8_t radix = (uint8_t)base;
  if (base == K_ATB_INT_AUTO) {
    ATB_INT_BASE detected = K_ATB_INT_DEC;
    size_t prefix_len = 0u;
    if (!String_DetectBaseUnsigned(digits, &detected, &prefix_len)) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
      return false;
    }
    radix = (uint8_t)detected;
    digits = atb_StrView_Shrink(digits, prefix_len, K_ATB_SPAN_SHRINK_FRONT);
  }

  uintmax_t magnitude = 0;
  struct atb_StrView tail = K_ATB_ANYSPAN_INVALID;
  if (!String_ParseDigits_u(digits, radix, &magnitude, &tail, err)) {
    return false;
  }

  if ((remaining == NULL) && (tail.size != 0u)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN);
    return false;
  }

  intmax_t signed_val = 0;
  if (is_negative) {
    const uintmax_t max_neg_mag = (uintmax_t)INTMAX_MAX + UINTMAX_C(1);
    if (magnitude > max_neg_mag) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
      return false;
    }
    signed_val = (magnitude == max_neg_mag) ? INTMAX_MIN : -(intmax_t)magnitude;
  } else {
    if (magnitude > (uintmax_t)INTMAX_MAX) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
      return false;
    }
    signed_val = (intmax_t)magnitude;
  }

  *value = signed_val;
  if (remaining != NULL) {
    *remaining = tail;
  }

  return true;
}

/*****************************************************************************/
/*                         CURSOR APPEND HELPERS                             */
/*****************************************************************************/

bool atb_String_AppendView(struct atb_StrSpan *const cursor,
                           struct atb_StrView view,
                           struct atb_Error *const err) {
  assert(cursor != NULL);
  assert(atb_StrSpan_IsValid(*cursor));
  assert(atb_StrView_IsValid(view));

  if (!atb_StrView_Copy(
          view, *cursor,
          (atb_View_Copy_Opt_t){.truncate = false, .overlap = false}, cursor)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
    return false;
  }

  return true;
}

bool atb_String_AppendChar(struct atb_StrSpan *const cursor, char ch,
                           struct atb_Error *const err) {
  return atb_String_AppendView(cursor, atb_StrView_From(&ch, 1u), err);
}

bool atb_String_AppendInt_u(struct atb_StrSpan *const cursor, uintmax_t value,
                            int base, struct atb_Error *const err) {
  assert(cursor != NULL);
  assert(atb_StrSpan_IsValid(*cursor));
  return atb_String_FromInt_u(value, base, *cursor, cursor, err);
}

bool atb_String_AppendInt_i(struct atb_StrSpan *const cursor, intmax_t value,
                            int base, struct atb_Error *const err) {
  assert(cursor != NULL);
  assert(atb_StrSpan_IsValid(*cursor));
  return atb_String_FromInt_i(value, base, *cursor, cursor, err);
}
