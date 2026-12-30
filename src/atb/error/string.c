#include "atb/error/string.h"

#include <stdio.h>
#include <string.h>

#include "atb/string.h"

bool atb_Error_ToString(struct atb_Error err, struct atb_StrSpan dest,
                        size_t *written) {
  if (!atb_StrSpan_IsValid(dest)) return false;

  char text[K_ATB_ERROR_STR_CAPACITY];
  const int n = snprintf(text, sizeof(text), "%08" PRIX32 ":%" PRId32,
                         err.category, err.code);
  if (n < 0 || (size_t)n >= sizeof(text) || (size_t)n >= dest.size)
    return false;

  memcpy(dest.data, text, (size_t)n + 1);
  if (written != NULL) *written = (size_t)n;
  return true;
}

bool atb_Error_FromString(struct atb_StrView str, struct atb_Error *err) {
  if (err == NULL || !atb_StrView_IsValid(str) || str.size < 10 ||
      str.size >= K_ATB_ERROR_STR_CAPACITY || str.data[8] != ':') {
    return false;
  }

  const struct atb_StrView domain = atb_StrView_First(str, 8);
  const struct atb_StrView number = atb_StrView_Last(str, str.size - 9);
  if (domain.data[0] == '+' || number.data[0] == '+' ||
      (number.size > 1 && number.data[0] == '0') ||
      (number.size > 1 && number.data[0] == '-' && number.data[1] == '0')) {
    return false;
  }

  uintmax_t category;
  intmax_t code;
  if (!atb_String_ToInt_u(domain, K_ATB_INT_HEX, &category, NULL,
                          K_ATB_ERROR_IGNORED) ||
      !atb_String_ToInt_i(number, K_ATB_INT_DEC, &code, NULL,
                          K_ATB_ERROR_IGNORED) ||
      (code < INT32_MIN) || (code > INT32_MAX)) {
    return false;
  }

  *err = atb_Error_Make((uint32_t)category, (int32_t)code);
  return true;
}
