/**
 * \file
 * \brief Preserve native errno values, including platform-specific extensions.
 */
#pragma once

#include <errno.h>

#include "atb/error.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Native codes have meaning only within the originating errno convention.
#define K_ATB_ERROR_ERRNO UINT32_C(2)

/**
 * \brief Store a captured errno value without translating it.
 * \param[out] err Optional error destination.
 * \param[in] code Native error number, representable as an int32_t.
 */
static inline void atb_Error_SetErrno(struct atb_Error *err, int code) {
  atb_Error_Set(err, K_ATB_ERROR_ERRNO, (atb_ErrorCode_t)code);
}

#if defined(__cplusplus)
}
#endif
