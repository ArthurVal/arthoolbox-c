/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include "atb/span/ints.h"

#define ATB_INTERNAL_DEFINE_INT_SPANS(T, NAME, ...)                           \
  ATB_SPAN_VIEW_DEFINE(, atb_Span_##NAME, atb_View_##NAME, T);                \
                                                                              \
  struct atb_Span_u8 atb_Span_##NAME##_AsBytes(struct atb_Span_##NAME span) { \
    assert(atb_Span_##NAME##_IsValid(span));                                  \
    size_t const size_bytes = atb_Span_##NAME##_SizeBytes(span);              \
    assert((size_bytes / sizeof(T)) == span.size);                            \
    return atb_Span_u8_From((uint8_t *)span.data, size_bytes);                \
  }                                                                           \
                                                                              \
  struct atb_View_u8 atb_View_##NAME##_AsBytes(struct atb_View_##NAME view) { \
    assert(atb_View_##NAME##_IsValid(view));                                  \
    size_t const size_bytes = atb_View_##NAME##_SizeBytes(view);              \
    assert((size_bytes / sizeof(T)) == view.size);                            \
    return atb_View_u8_From((uint8_t const *)view.data, size_bytes);          \
  }

ATB_INTS_X_FOREACH(ATB_INTERNAL_DEFINE_INT_SPANS)

#undef ATB_INTERNAL_DEFINE_INT_SPANS
