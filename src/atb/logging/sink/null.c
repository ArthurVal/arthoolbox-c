#include "atb/logging/sink/null.h"

static bool LogSink_Null_Write(void *ctx, const struct atb_LogRecord *record,
                               struct atb_Error *err) {
  (void)ctx;
  (void)record;
  (void)err;
  return true;
}

struct atb_LogSink atb_LogSink_Null(void) {
  return (struct atb_LogSink){
      .ctx = NULL,
      .write = LogSink_Null_Write,
      .flush = NULL,
  };
}
