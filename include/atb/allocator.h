/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

#include "atb/error.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Represent a generic allocator interface
struct atb_Allocator {
  void *data; /*!< Internal allocator data forwarded at each call */

  /// Optional interface in charge of destructing/deleting the allocator
  void (*Delete)(void *data);

  /// Mandatory interface in charge of allocating a memory block of \a size
  /// bytes (with size > 0). Whenever \a orig is non-NULL, performs a
  /// reallocation. Returns NULL on failure, leaving \a orig untouched.
  void *(*Alloc)(void *data, void *orig, size_t size,
                 struct atb_Error *const err);

  /// Mandatory interface in charge of freeing/releasing a memory block
  bool (*Release)(void *data, void *mem, struct atb_Error *const err);
};

/**
 *  \brief Delete/destruct the allocator
 *
 *  \pre self != NULL
 *  \post _Alloc/_Release functions cannot be used anymore
 */
static inline void atb_Allocator_Delete(struct atb_Allocator const *const self);

/**
 *  \brief (Re)Allocate \a size bytes of memory.
 *
 *  \param[in] self Allocator instance
 *  \param[in] orig If non-NULL, pointer to previously allocated block to resize
 *  \param[in] size Number of bytes to (re-)allocate (must be > 0 to succeed)
 *  \param[out] err Optional error set when failure occurs:
 *                  - K_ATB_ERROR_GENERIC_INVALID_ARGUMENT: \a size == 0
 *                  - Allocator-specific error (e.g. NOT_ENOUGH_MEMORY)
 *
 *  \return void* The allocated memory block, or NULL on failure (in which case
 *                \a orig is left untouched and remains valid).
 *
 *  \pre self != NULL
 *  \pre self->Alloc != NULL
 */
static inline void *atb_Allocator_Alloc(struct atb_Allocator const *const self,
                                        void *orig, size_t size,
                                        struct atb_Error *const err);

/**
 *  \brief Free/release the underlying allocated memory block.
 *
 *  \param[in] self Allocator instance
 *  \param[inout] mem Pointer to the memory block pointer to deallocate. Set to
 *                    NULL on success (no-op returning true if `*mem == NULL`).
 *  \param[out] err Optional error set when failure occurs.
 *
 *  \return bool True on success. False on failure, with \a err set accordingly
 *               and `*mem` left untouched.
 *
 *  \pre self != NULL
 *  \pre self->Release != NULL
 *  \pre mem != NULL
 */
static inline bool atb_Allocator_Release(struct atb_Allocator const *const self,
                                         void **mem,
                                         struct atb_Error *const err);

/*****************************************************************************/
/*                         STATIC INLINE DEFINITIONS                         */
/*****************************************************************************/

static inline void atb_Allocator_Delete(
    struct atb_Allocator const *const self) {
  assert(self != NULL);
  if (self->Delete != NULL) {
    self->Delete(self->data);
  }
}

static inline void *atb_Allocator_Alloc(struct atb_Allocator const *const self,
                                        void *orig, size_t size,
                                        struct atb_Error *const err) {
  assert(self != NULL);
  assert(self->Alloc != NULL);

  if (size == 0u) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return NULL;
  }

  return self->Alloc(self->data, orig, size, err);
}

static inline bool atb_Allocator_Release(struct atb_Allocator const *const self,
                                         void **mem,
                                         struct atb_Error *const err) {
  assert(self != NULL);
  assert(self->Release != NULL);
  assert(mem != NULL);

  bool success = true;

  if (*mem != NULL) {
    if (self->Release(self->data, *mem, err)) {
      *mem = NULL;
    } else {
      success = false;
    }
  }

  return success;
}

#if defined(__cplusplus)
}
#endif
