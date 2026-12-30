/**
 * \file
 * \brief Formatted log records for synchronous delivery to a sink.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "atb/error/generic.h"
#include "atb/span/string.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief One formatted record split into consecutive byte ranges.
 *
 * A sink writes each part in order, using its explicit byte length. Embedded
 * nulls are data. The formatter supplies any separators and trailing newline.
 *
 * The producer keeps the array and all referenced bytes alive until the sink
 * returns. A sink that retains a record must copy the bytes it needs.
 */
struct atb_LogRecord {
  const struct atb_StrView *parts; /*!< Borrowed array. May be NULL if empty. */
  size_t count;                    /*!< Number of views in \a parts. */
};

/**
 * \brief Validate the record and sum the byte lengths of its parts.
 *
 * \param[in] record Record to measure. A zero-part record has size zero.
 * \param[out] size Total byte count. Left unchanged on failure.
 * \param[out] err Optional. Set to K_ATB_ERROR_GENERIC_INVALID_ARGUMENT for
 *                 malformed input or K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE for
 *                 overflow. Left unchanged on success.
 * \return False for a NULL record or size, a missing nonempty array, an invalid
 *         string view or a sum greater than SIZE_MAX. True otherwise.
 */
static inline bool atb_LogRecord_GetSize(const struct atb_LogRecord *record,
                                         size_t *size, struct atb_Error *err) {
  if (record == NULL || size == NULL ||
      (record->count != 0 && record->parts == NULL)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }

  size_t total = 0;
  for (size_t i = 0; i < record->count; ++i) {
    const struct atb_StrView part = record->parts[i];

    if (!atb_StrView_IsValid(part)) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
      return false;
    }
    if (part.size > SIZE_MAX - total) {
      atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE);
      return false;
    }

    total += part.size;
  }
  *size = total;
  return true;
}

/**
 * \brief Check that every part is valid and the total size fits in size_t.
 *
 * \param[in] record Record to check. Each view must have a non-NULL data
 *                pointer, including zero-length views.
 * \return True if atb_LogRecord_GetSize() can measure the record, including
 *         an empty one. False for NULL or an invalid record.
 */
static inline bool atb_LogRecord_IsValid(const struct atb_LogRecord *record) {
  size_t size;
  return atb_LogRecord_GetSize(record, &size, K_ATB_ERROR_IGNORED);
}

#if defined(__cplusplus)
}
#endif
