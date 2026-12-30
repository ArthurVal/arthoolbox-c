/**
 * \file
 * \brief Synchronous output interface for formatted log records.
 */
#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

#include "atb/error/generic.h"
#include "atb/export.h"
#include "atb/logging/record.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Destination for complete, formatted log records.
 *
 * Copies share the same borrowed context. The caller keeps that context
 * alive while any copy is in use. Callbacks return true on success and
 * leave the error destination unchanged. On failure they return false and
 * set \a err if supplied. Pass K_ATB_ERROR_IGNORED to discard diagnostics.
 * The sink forwards callback errors without translating their category.
 */
struct atb_LogSink {
  void *ctx; /*!< Implementation-specific context. May be NULL. */

  /// Required. Consume the parts in order before returning. Copy any bytes
  /// needed later. A failed write may have delivered part of the record.
  bool (*write)(void *ctx, const struct atb_LogRecord *record,
                struct atb_Error *err);

  /// Optional. Deliver any buffered bytes to the destination.
  bool (*flush)(void *ctx, struct atb_Error *err);
};

/** \return A file sink borrowing the current standard error stream. */
ATB_PUBLIC struct atb_LogSink atb_LogSink_Default(void);

/** \return True if \a sink is non-NULL and provides a write callback. */
static inline bool atb_LogSink_IsValid(const struct atb_LogSink *sink) {
  return sink != NULL && sink->write != NULL;
}

/**
 * \brief Dispatch a previously validated record.
 * \param[in] sink Output destination.
 * \param[in] record Formatted record to write synchronously.
 * \param[out] err Optional callback error on failure.
 * \pre atb_LogSink_IsValid(sink)
 * \pre atb_LogRecord_IsValid(record)
 * \return The write callback's result.
 */
static inline bool atb_LogSink_WriteRaw(const struct atb_LogSink *sink,
                                        const struct atb_LogRecord *record,
                                        struct atb_Error *err) {
  assert(atb_LogSink_IsValid(sink));
  assert(atb_LogRecord_IsValid(record));
  return sink->write(sink->ctx, record, err);
}

/**
 * \brief Validate the entire record before passing it to the sink.
 * \param[in] sink Output destination.
 * \param[in] record Formatted record to write synchronously.
 * \param[out] err Optional. Invalid arguments and size overflow use the
 *                 generic category. Otherwise the callback supplies the error.
 * \return False for an invalid sink or record, otherwise the callback result.
 */
static inline bool atb_LogSink_Write(const struct atb_LogSink *sink,
                                     const struct atb_LogRecord *record,
                                     struct atb_Error *err) {
  if (!atb_LogSink_IsValid(sink))  {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }
  size_t size;
  if (!atb_LogRecord_GetSize(record, &size, err)) return false;
  return sink->write(sink->ctx, record, err);
}

/**
 * \brief Flush a previously validated sink.
 * \param[in] sink Output destination.
 * \param[out] err Optional callback error on failure.
 * \pre atb_LogSink_IsValid(sink)
 * \return The flush callback's result, or true if no callback is provided.
 */
static inline bool atb_LogSink_FlushRaw(const struct atb_LogSink *sink,
                                        struct atb_Error *err) {
  assert(atb_LogSink_IsValid(sink));
  return sink->flush == NULL || sink->flush(sink->ctx, err);
}

/**
 * \brief Flush buffered output if the sink supports it.
 * \param[in] sink Output destination.
 * \param[out] err Optional. K_ATB_ERROR_GENERIC_INVALID_ARGUMENT for an
 *                 invalid sink, otherwise the callback error on failure.
 * \return False for an invalid sink or a failed flush, true otherwise.
 */
static inline bool atb_LogSink_Flush(const struct atb_LogSink *sink,
                                     struct atb_Error *err) {
  if (!atb_LogSink_IsValid(sink)) {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_INVALID_ARGUMENT);
    return false;
  }
  return atb_LogSink_FlushRaw(sink, err);
}

#if defined(__cplusplus)
}
#endif
