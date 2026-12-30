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
 * Both operations preserve the caller's errno. On failure they report
 * K_ATB_ERROR_ERRNO with the native code, or K_ATB_ERROR_GENERIC_IO_ERROR
 * if the stream operation supplied no code. A buffered failure may first
 * surface during a flush.
 *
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
