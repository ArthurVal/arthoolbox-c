#include "atb/logging/level.h"

#include <assert.h>

bool atb_LogLvl_FromString(struct atb_StrView str, ATB_LOG_LVL *const lvl) {
  assert(atb_StrView_IsValid(str));
  assert(lvl != NULL);

#define ATB_LOG_MATCH_LEVEL(NAME, VALUE)                         \
  if (atb_StrView_Eq(str, atb_StrView_From_StrLiteral(#NAME))) { \
    *lvl = K_ATB_LOG_##NAME;                                     \
    return true;                                                 \
  }

  ATB_LOG_X_FOREACH_LVL(ATB_LOG_MATCH_LEVEL)
#undef ATB_LOG_MATCH_LEVEL

  return false;
}
