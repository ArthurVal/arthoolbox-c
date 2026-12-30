/** \file
 *  \brief Error values identified by a domain and a signed code.
 */
#pragma once

#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h> /* NULL */
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

/// Underlying Error Category type
typedef uint32_t atb_ErrorCategory_t;

/// Underlying Error Code type
typedef int32_t atb_ErrorCode_t;

/// Error described using an error code (int) and an error category, use to
/// describe and distinguish code values between different domains.
struct atb_Error {
  atb_ErrorCategory_t category; /*!< Error domain/category */
  atb_ErrorCode_t code;         /*!< Error code */
};

static_assert(sizeof(struct atb_Error) == 8, "Unexpected error size");
static_assert(offsetof(struct atb_Error, code) == 4, "Unexpected code offset");

/* Format string helper ****************************************************/

/// Diagnostic printf format. Pass a side-effect-free error expression.
#define K_ATB_FMT_ERROR "{.category=0x%08" PRIX32 ", .code=%" PRId32 "}"
#define ATB_FMT_VA_ARG_ERROR(err) (err).category, (err).code

/* Constant ****************************************************************/

/// Pass as an optional error destination to discard diagnostics.
#define K_ATB_ERROR_IGNORED ((struct atb_Error *)NULL)

/// Category for codes with no associated domain.
#define K_ATB_ERROR_RAW UINT32_C(0)

/**
 * \brief Build a category from four bytes, most significant byte first.
 *
 * Use ASCII bytes for interoperable FourCC identifiers. For example,
 * ATB_ERROR_CATEGORY('C', 'U', 'R', 'L') is 0x4355524C on ASCII systems.
 * The application must coordinate identifiers between independent producers.
 */
#define ATB_ERROR_CATEGORY(a, b, c, d)                               \
  (((uint32_t)(uint8_t)(a) << 24) | ((uint32_t)(uint8_t)(b) << 16) | \
   ((uint32_t)(uint8_t)(c) << 8) | (uint32_t)(uint8_t)(d))

/// Initialize an error, including in static storage.
#define atb_Error_INIT(category_, code_) {(category_), (code_)}

/// Construct an error. Unknown categories and all signed codes are allowed.
static inline struct atb_Error atb_Error_Make(atb_ErrorCategory_t category,
                                              atb_ErrorCode_t code) {
  const struct atb_Error err = atb_Error_INIT(category, code);
  return err;
}

/// Test an exact category and code pair.
static inline bool atb_Error_Is(struct atb_Error err,
                                atb_ErrorCategory_t category,
                                atb_ErrorCode_t code) {
  return err.category == category && err.code == code;
}

/// Compare both fields without translating between categories.
static inline bool atb_Error_Eq(struct atb_Error lhs, struct atb_Error rhs) {
  return atb_Error_Is(lhs, rhs.category, rhs.code);
}

/// Return true for a NULL output pointer.
static inline bool atb_Error_IsIgnored(struct atb_Error const *const self) {
  return self == K_ATB_ERROR_IGNORED;
}

/// Store the pair if the caller supplied a destination.
static inline void atb_Error_Set(struct atb_Error *const self,
                                 atb_ErrorCategory_t cat,
                                 atb_ErrorCode_t code) {
  if (!atb_Error_IsIgnored(self)) {
    *self = atb_Error_Make(cat, code);
  }
}

/// Store a raw code unless the destination is ignored.
static inline void atb_RawError_Set(struct atb_Error *const self,
                                    atb_ErrorCode_t code) {
  atb_Error_Set(self, K_ATB_ERROR_RAW, code);
}

/// Encode the category in bits 63..32 and the code modulo 2^32 in bits 31..0.
static inline uint64_t atb_Error_ToU64(struct atb_Error err) {
  return ((uint64_t)err.category << 32) | (uint32_t)err.code;
}

/// Decode any packed value, including unknown categories and negative codes.
static inline struct atb_Error atb_Error_FromU64(uint64_t value) {
  const uint32_t bits = (uint32_t)value;
  // Avoid converting an out-of-range unsigned value directly to int32_t.
  const int32_t code =
      bits <= INT32_MAX ? (int32_t)bits : -1 - (int32_t)(UINT32_MAX - bits);
  return atb_Error_Make((uint32_t)(value >> 32), code);
}

#if defined(__cplusplus)
} /* extern "C" */
#endif
