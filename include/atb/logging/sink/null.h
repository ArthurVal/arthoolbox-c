/**
 * \file
 * \brief Stateless sink that discards log records.
 */
#pragma once

#include "atb/export.h"
#include "atb/logging/sink.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Create a sink that discards records without producing output.
 *
 * atb_LogSink_Write() still validates each record and reports invalid input.
 * Valid writes and flushes succeed without modifying the error destination.
 *
 * \return A valid sink with no context or buffered data.
 */
ATB_PUBLIC struct atb_LogSink atb_LogSink_Null(void);

#if defined(__cplusplus)
}
#endif
