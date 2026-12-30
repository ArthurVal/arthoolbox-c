/**
 * \file
 * \brief Synchronous output interface for formatted log records.
 */
#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

#include "atb/export.h"
#include "atb/logging/record.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Destination for complete, formatted log records.
 *
 * Copies share the same borrowed context. The caller keeps that context
 * alive while any copy is in use. Callbacks return true on success.
 */
struct atb_LogSink {
  void *ctx; /*!< Implementation-specific context. May be NULL. */

  /// Required. Consume the parts in order before returning. Copy any bytes
  /// needed later. A failed write may have delivered part of the record.
  bool (*write)(void *ctx, const struct atb_LogRecord *record);

  /// Optional. Deliver any buffered bytes to the destination.
  bool (*flush)(void *ctx);
};

/** \return A file sink borrowing the current standard error stream. */
ATB_PUBLIC struct atb_LogSink atb_LogSink_Default(void);

/** \return True if \a sink is non-NULL and provides a write callback. */
static inline bool atb_LogSink_IsValid(const struct atb_LogSink *sink) {
  return sink != NULL && sink->write != NULL;
}

/**
 * \brief Dispatch a previously validated record.
 * \pre atb_LogSink_IsValid(sink)
 * \pre atb_LogRecord_IsValid(record)
 * \return The write callback's result.
 */
static inline bool atb_LogSink_WriteRaw(const struct atb_LogSink *sink,
                                        const struct atb_LogRecord *record) {
  assert(atb_LogSink_IsValid(sink));
  assert(atb_LogRecord_IsValid(record));
  return sink->write(sink->ctx, record);
}

/**
 * \brief Validate the entire record before passing it to the sink.
 * \return False for an invalid sink or record, otherwise the callback result.
 */
static inline bool atb_LogSink_Write(const struct atb_LogSink *sink,
                                     const struct atb_LogRecord *record) {
  if (!atb_LogSink_IsValid(sink) || !atb_LogRecord_IsValid(record))
    return false;
  return sink->write(sink->ctx, record);
}

/**
 * \brief Flush a previously validated sink.
 * \pre atb_LogSink_IsValid(sink)
 * \return The flush callback's result, or true if no callback is provided.
 */
static inline bool atb_LogSink_FlushRaw(const struct atb_LogSink *sink) {
  assert(atb_LogSink_IsValid(sink));
  return sink->flush == NULL || sink->flush(sink->ctx);
}

/**
 * \brief Flush buffered output if the sink supports it.
 * \return False for an invalid sink or a failed flush, true otherwise.
 */
static inline bool atb_LogSink_Flush(const struct atb_LogSink *sink) {
  return atb_LogSink_IsValid(sink) && atb_LogSink_FlushRaw(sink);
}

#if defined(__cplusplus)
}
#endif
