/**
 * \file
 * \brief Log severity levels, validation and conversion to text.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "atb/export.h"
#include "atb/span/string.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Expand \a DO once per log level in increasing order of severity.
 *
 * \param[in] DO Macro that receives the unprefixed name token, its numeric
 * value.
 *
 * For example, the first expansion of \c ATB_LOG_X_FOREACH_LVL(PRINT)
 * is \c PRINT(TRACE,10). The macro supplies no separators.
 */
#define ATB_LOG_X_FOREACH_LVL(DO) \
  DO(TRACE, 10)                   \
  DO(DEBUG, 20)                   \
  DO(INFO, 30)                    \
  DO(WARNING, 40)                 \
  DO(ERROR, 50)                   \
  DO(FATAL, 60)

#define ATB_INTERNAL_LOG_CREATE_ENUM(NAME, VALUE) K_ATB_LOG_##NAME = VALUE,

/**
 * \brief Severity of a log event, from K_ATB_LOG_TRACE to K_ATB_LOG_FATAL.
 *
 * Higher values indicate greater severity. Only the following values are
 * valid, so use ATB_LOG_LVL_IsValid() to check for gaps between levels.
 *
 * - K_ATB_LOG_TRACE (10) Detailed execution steps.
 * - K_ATB_LOG_DEBUG (20) Diagnostic information for debugging.
 * - K_ATB_LOG_INFO (30) Normal operational events.
 * - K_ATB_LOG_WARNING (40) Unexpected conditions that allow work to continue.
 * - K_ATB_LOG_ERROR (50) Failures that prevent an operation from succeeding.
 * - K_ATB_LOG_FATAL (60) Failures that prevent continued operation.
 */
typedef enum {
  ATB_LOG_X_FOREACH_LVL(ATB_INTERNAL_LOG_CREATE_ENUM)
} ATB_LOG_LVL;
#undef ATB_INTERNAL_LOG_CREATE_ENUM

/**
 * \brief Get the uppercase name of a log level without the K_ATB_LOG_ prefix.
 *
 * \param[in] lvl Log level to describe.
 * \return A string literal (e.g. "INFO" for K_ATB_LOG_INFO), or NULL if
 *         \a lvl is not a defined level.
 */
static inline const char *atb_LogLvl_ToString(ATB_LOG_LVL lvl) {
#define ATB_INTERNAL_LOG_RETURN_ENUM_NAME(NAME, VALUE) \
  case K_ATB_LOG_##NAME:                               \
    return #NAME;

  switch (lvl) { ATB_LOG_X_FOREACH_LVL(ATB_INTERNAL_LOG_RETURN_ENUM_NAME) }
  return NULL;

#undef ATB_INTERNAL_LOG_RETURN_ENUM_NAME
}

/**
 * \brief Check whether a value matches a defined log level.
 *
 * \param[in] lvl Value to check.
 * \return True for a defined level, false otherwise (including values
 *         between consecutive levels).
 */
static inline bool atb_LogLvl_IsValid(ATB_LOG_LVL lvl) {
  return atb_LogLvl_ToString(lvl) != NULL;
}

/**
 * \brief Parse the exact uppercase name returned by atb_LogLvl_ToString().
 *
 * \param[in] str Level name without surrounding whitespace. No terminating
 *                null character is required.
 * \param[out] lvl Parsed level. Left unchanged on failure.
 *
 * \return True if the entire view matches a level name, false otherwise.
 *
 * \pre atb_StrView_IsValid(str)
 * \pre lvl != NULL
 */
ATB_PUBLIC bool atb_LogLvl_FromString(struct atb_StrView str, ATB_LOG_LVL *lvl);

#if defined(__cplusplus)
}
#endif
