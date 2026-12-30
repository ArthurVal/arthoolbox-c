/**
 * \file
 * \brief Structured log events and optional call-site information.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#include "atb/logging/level.h"
#include "atb/span/string.h"

#if defined(__cplusplus)
extern "C" {
#endif

/** \brief Source location of a logging call. */
struct atb_LogLocation {
  const char *file; /*!< Borrowed, null-terminated source file name. */
  const char *func; /*!< Borrowed, null-terminated function name. */
  int line;         /*!< One-based source line number. */
};

/** \brief Capture the current file, function and line inside a function.
 */
#define atb_LogLocation_INIT {__FILE__, __func__, __LINE__}

/**
 * \brief Check that a source location supplies both names and a positive line.
 *
 * \param[in] location Location to check.
 * \return True if the location and both name pointers are non-NULL and
 *         the line number is positive.
 */
static inline bool atb_LogLocation_IsValid(
    const struct atb_LogLocation *location) {
  return location != NULL && location->file != NULL && location->func != NULL &&
         location->line > 0;
}

/**
 * \brief Information passed to a formatter for a single logging call.
 *
 * The logger keeps the message bytes, location and names alive until
 * formatting completes. Any severity may carry a location, including TRACE.
 */
struct atb_LogEvent {
  ATB_LOG_LVL lvl;        /*!< Severity of the event. */
  struct timespec stamp;  /*!< Event timestamp with normalized nanoseconds. */
  struct atb_StrView msg; /*!< Borrowed message body. */
  const struct atb_LogLocation *location; /*!< Optional call site, or NULL. */
};

/**
 * \brief Validate a structured log event.
 *
 * \param[in] event Event to check.
 * \return True for a non-NULL event with a defined level, nanoseconds in
 *         [0, 999999999], a valid string view and a valid location if present.
 */
static inline bool atb_LogEvent_IsValid(const struct atb_LogEvent *event) {
  return (event != NULL) && atb_LogLvl_IsValid(event->lvl) &&
         (event->stamp.tv_nsec >= 0) && (event->stamp.tv_nsec < 1000000000L) &&
         atb_StrView_IsValid(event->msg) &&
         ((event->location == NULL) ||
          atb_LogLocation_IsValid(event->location));
}

#if defined(__cplusplus)
}
#endif
