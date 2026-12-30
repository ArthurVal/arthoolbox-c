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

#if defined(__cplusplus)
} /* extern "C" */
#endif
