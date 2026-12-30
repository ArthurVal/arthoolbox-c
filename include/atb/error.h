#pragma once

#include <assert.h>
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

#define K_ATB_FMT_ERROR "{.category=%#.2X, .code=%i}"
#define ATB_FMT_VA_ARG_ERROR(err) (err).category, (err).code

/* Constant ****************************************************************/

/// Sentinel value used to signal that we wish to ignore an error when calling a
/// function
#define K_ATB_ERROR_IGNORED (struct atb_Error *)NULL

/* Operations **************************************************************/

/**
 *  \return bool True whenever the error is IGNORED. False otherwise.
 *  \important An ignored error is not usable what so ever.
 */
static inline bool atb_Error_IsIgnored(struct atb_Error const *const self);

/* -- Setting **************************************************************/

/**
 *  \brief Set the underlying error to the category/code pair, IFF the error is
 *         not ignored.
 *
 *  \param[in] cat The new category associated to the error code
 *  \param[in] code The corresponding error code of this error
 */
static inline void atb_Error_Set(struct atb_Error *const self,
                                 atb_ErrorCategory_t cat, atb_ErrorCode_t code);

/// Category for codes with no associated domain.
#define K_ATB_ERROR_RAW UINT32_C(0)

/*****************************************************************************/
/*                         STATIC INLINE DEFINITIONS                         */
/*****************************************************************************/

static inline bool atb_Error_IsIgnored(struct atb_Error const *const self) {
  return self == K_ATB_ERROR_IGNORED;
}

static inline void atb_Error_Set(struct atb_Error *const self,
                                 atb_ErrorCategory_t cat,
                                 atb_ErrorCode_t code) {
  if (!atb_Error_IsIgnored(self)) {
    self->category = cat;
    self->code = code;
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
