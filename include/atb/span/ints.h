/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "atb/export.h"
#include "atb/ints.h"
#include "atb/span.h"

#if defined(__cplusplus)
extern "C" {
#endif

#define ATB_INTERNAL_DECLARE_INT_SPANS(T, NAME, ...) \
  ATB_SPAN_VIEW_DECLARE(ATB_PUBLIC extern, atb_Span_##NAME, atb_View_##NAME, T);

ATB_INTS_X_FOREACH(ATB_INTERNAL_DECLARE_INT_SPANS)

#undef ATB_INTERNAL_DECLARE_INT_SPANS

/**@{*/
/**
 * \brief Reinterpret an integer span or view as a raw byte span/view (u8).
 *
 * \param[in] span, view Valid integer span or view to inspect as raw bytes.
 *
 * \returns struct atb_[Span|View]_u8 Byte span/view over the same memory range,
 *          with size equal to `span.size * sizeof(T)`.
 *
 * \note Viewing an integer array as `uint8_t` (character type) satisfies
 *       alignment and C11 strict-aliasing rules; byte order reflects host
 *       endianness.
 *
 * \pre atb_[Span|View]_<INT>_IsValid(span)
 * \pre span.size <= (SIZE_MAX / sizeof(T))
 */
#define ATB_INTERNAL_DECLARE_INT_SPAN_AS_BYTES(T, NAME, ...)      \
  ATB_PUBLIC extern struct atb_Span_u8 atb_Span_##NAME##_AsBytes( \
      struct atb_Span_##NAME span);                               \
  ATB_PUBLIC extern struct atb_View_u8 atb_View_##NAME##_AsBytes( \
      struct atb_View_##NAME view);

ATB_INTS_X_FOREACH(ATB_INTERNAL_DECLARE_INT_SPAN_AS_BYTES)

#undef ATB_INTERNAL_DECLARE_INT_SPAN_AS_BYTES
/**@}*/

#if defined(__cplusplus)
}
#endif
