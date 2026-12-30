#include "atb/logging/sink/file.h"

static bool LogSink_File_Write(void *ctx, const struct atb_LogRecord *record) {
  FILE *stream = ctx;
  for (size_t i = 0; i < record->count; ++i) {
    const struct atb_StrView part = record->parts[i];
    if (part.size == 0) continue;
    if (fwrite(part.data, 1, part.size, stream) != part.size) return false;
  }
  return true;
}

static bool LogSink_File_Flush(void *ctx) { return fflush(ctx) == 0; }

struct atb_LogSink atb_LogSink_File(FILE *stream) {
  if (stream == NULL) return (struct atb_LogSink){0};
  return (struct atb_LogSink){
      .ctx = stream,
      .write = LogSink_File_Write,
      .flush = LogSink_File_Flush,
  };
}

struct atb_LogSink atb_LogSink_Default(void) { return atb_LogSink_File(stderr); }
