/**
 * \file
 * \brief Log sink for C standard I/O streams.
 */
#pragma once

#include <stdio.h>

#include "atb/export.h"
#include "atb/logging/sink.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \brief Create a sink that writes record parts with fwrite().
 *
 * The sink adds no separators or newline. It uses the stream's buffering
 * and text or binary mode. Call atb_LogSink_Flush() to request fflush().
 * Serialize access to shared streams if records must remain contiguous.
 *
 * \param[in] stream Writable stream suitable for byte output. The caller
 *                   keeps it open and remains responsible for closing it.
 * \return A sink borrowing \a stream, or an invalid sink for NULL.
 */
ATB_PUBLIC struct atb_LogSink atb_LogSink_File(FILE *stream);

#if defined(__cplusplus)
}
#endif
