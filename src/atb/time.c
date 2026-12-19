#include "atb/time.h"

#include <assert.h>
#include <stdlib.h> /* labs */

static bool stamp_ToNs(uint64_t stamp, struct atb_Ratio to_sec,
                       uint64_t *const dest) {
  assert(to_sec.den != 0);
  assert(dest != NULL);

  bool success = true;
  int cmp;

  if (!atb_Ratio_Compare(to_sec, K_ATB_NS, &cmp)) {
    success = false;
  } else if (cmp != K_ATB_CMP_EQUAL) {
    success = atb_Ratio_Div(to_sec, K_ATB_NS, &(to_sec)) &&
              atb_Ratio_Reduce(to_sec, &(to_sec)) &&
              atb_Ratio_Apply_u64(to_sec, stamp, &(stamp));
  }

  if (success) {
    *dest = stamp;
  }

  return success;
}

bool atb_timespec_Set(struct timespec *const self, uint64_t stamp,
                      struct atb_Ratio to_sec) {
  assert(self != NULL);
  assert(to_sec.den != 0);

  bool success = false;
  uint64_t sec = 0;
  uint64_t nsec = 0;

  if (atb_Ratio_Ge(to_sec, K_ATB_RATIO_1)) {
    if (atb_Ratio_Apply_u64(to_sec, stamp, &sec)) {
      nsec = 0;
      success = true;
    }
  } else if (stamp_ToNs(stamp, to_sec, &stamp)) {
    sec = stamp / K_ATB_NS.den;
    nsec = stamp % K_ATB_NS.den;
    success = true;
  }

  if (success) {
    /* C11 guarantees 'struct timespec { time_t tv_sec; long tv_nsec; }',
     * so the member types can be named directly instead of relying on the
     * GNU '__typeof__' extension. */
    time_t casted_sec = (time_t)sec;
    if ((casted_sec >= 0) && ((uint64_t)casted_sec == sec)) {
      self->tv_sec = casted_sec;
      self->tv_nsec = (long)nsec;
    } else {
      success = false;
    }
  }

  return success;
}

atb_Cmp_t atb_timespec_Compare(struct timespec lhs, struct timespec rhs) {
  if (lhs.tv_sec < rhs.tv_sec) {
    return K_ATB_CMP_LESS;
  } else if (lhs.tv_sec > rhs.tv_sec) {
    return K_ATB_CMP_GREATER;
  } else {
    if (lhs.tv_nsec == rhs.tv_nsec) {
      return K_ATB_CMP_EQUAL;
    } else if (lhs.tv_nsec > rhs.tv_nsec) {
      return K_ATB_CMP_GREATER;
    } else {
      return K_ATB_CMP_LESS;
    }
  }
}

bool atb_Time_RetryCall(struct atb_Time_RetryPredicate predicate, size_t count,
                        struct timespec delay) {
  assert(predicate.function != NULL);

  /* Any negative timespecs cancel the retries */
  if (atb_timespec_Le(delay, (struct timespec){0, 0})) {
    count = 0;
  }

  bool succeeded = predicate.function(predicate.args);
  while ((!succeeded) && (count-- != 0)) {
    /* TODO: Handle EINTR when receiving signals ? */
    if (nanosleep(&delay, NULL) == -1) break;

    succeeded = predicate.function(predicate.args);
  }

  return succeeded;
}
