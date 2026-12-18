/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include "atb/allocator/default.h"

#include <stdlib.h>

static void *DefaultAllocator_Alloc(void *data, void *orig, size_t size,
                                    struct atb_Error *const err) {
  (void)data;

  if (size == 0u) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return NULL;
  }

  void *const mem = realloc(orig, size);
  if (mem == NULL) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_NOT_ENOUGH_MEMORY);
  }

  return mem;
}

static bool DefaultAllocator_Release(void *data, void *mem,
                                     struct atb_Error *const err) {
  (void)data;
  (void)err;
  free(mem);
  return true;
}

struct atb_Allocator const *atb_DefaultAllocator(void) {
  static struct atb_Allocator const m_default_allocator = {
      .data = NULL,
      .Delete = NULL,
      .Alloc = DefaultAllocator_Alloc,
      .Release = DefaultAllocator_Release,
  };

  return &(m_default_allocator);
}
