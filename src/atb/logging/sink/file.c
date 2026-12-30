#include "atb/logging/sink/file.h"

#include "atb/error/errno.h"

static void LogSink_File_SetError(struct atb_Error *err, int code) {
  if (code != 0) {
    atb_Error_SetErrno(err, code);
  } else {
    atb_GenericError_Set(err, K_ATB_ERROR_GENERIC_IO_ERROR);
  }
}

static bool LogSink_File_Write(void *ctx, const struct atb_LogRecord *record,
                               struct atb_Error *err) {
  FILE *stream = ctx;
  const int saved = errno;
  for (size_t i = 0; i < record->count; ++i) {
    const struct atb_StrView part = record->parts[i];
    if (part.size == 0) continue;
    errno = 0;
    if (fwrite(part.data, 1, part.size, stream) != part.size) {
      LogSink_File_SetError(err, errno);
      errno = saved;
      return false;
    }
  }
  errno = saved;
  return true;
}

static bool LogSink_File_Flush(void *ctx, struct atb_Error *err) {
  const int saved = errno;
  errno = 0;
  const bool ok = fflush(ctx) == 0;
  if (!ok) LogSink_File_SetError(err, errno);
  errno = saved;
  return ok;
}

struct atb_LogSink atb_LogSink_File(FILE *stream) {
  if (stream == NULL) return (struct atb_LogSink){0};
  return (struct atb_LogSink){
      .ctx = stream,
      .write = LogSink_File_Write,
      .flush = LogSink_File_Flush,
  };
}

struct atb_LogSink atb_LogSink_Default(void) {
  return atb_LogSink_File(stderr);
}
