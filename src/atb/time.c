#include "atb/time.h"

#include <assert.h>
#include <stdlib.h> /* labs */

#include "atb/ints.h"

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

/* Compute the 'sec'/'nsec' of a stamp whose ratio to seconds is NOT an exact
 * integer (e.g. {3, 2} == 1.5 second per stamp).
 *
 * The result is derived from the total nanoseconds:
 *   total_ns = stamp * to_sec * K_ATB_NS.den
 *   sec      = total_ns / K_ATB_NS.den
 *   nsec     = total_ns % K_ATB_NS.den
 *
 * 'total_ns' itself is never materialized (it could overflow uint64_t even
 * when 'sec'/'nsec' are representable). Splitting
 * 'stamp = (quotient * to_sec.den) + remainder' gives:
 *   stamp * to_sec.num = (quotient * to_sec.num) * to_sec.den
 *                        + (remainder * to_sec.num)
 * so every intermediate computation fits in a uint64_t: 'remainder' and
 * 'to_sec.num' are both at most 32 bits wide, thus 'remainder * to_sec.num'
 * fits in 64 bits, and so does
 * '(remainder * to_sec.num) % to_sec.den * K_ATB_NS.den'.
 *
 * \return True when the computation succeeds. False on overflow, with sec
 *         and nsec left unchanged.
 */
static bool stamp_ToTimespec(uint64_t stamp, struct atb_Ratio to_sec,
                             uint64_t *const sec, uint64_t *const nsec) {
  assert(to_sec.den != 0);
  assert(sec != NULL);
  assert(nsec != NULL);

  bool success = false;
  uint64_t out_sec = 0;
  uint64_t rem_num = 0;
  uint64_t rem_ns = 0;

  const uint64_t quotient = stamp / to_sec.den;
  const uint64_t remainder = stamp % to_sec.den;

  /* Computed into locals: sec/nsec are only written on success */
  if (atb_Mul_Safely_u64(quotient, to_sec.num, &out_sec) &&
      atb_Mul_Safely_u64(remainder, to_sec.num, &rem_num) &&
      atb_Add_Safely_u64(out_sec, rem_num / to_sec.den, &out_sec) &&
      atb_Mul_Safely_u64(rem_num % to_sec.den, K_ATB_NS.den, &rem_ns)) {
    *sec = out_sec;
    *nsec = rem_ns / to_sec.den;
    success = true;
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
    if ((to_sec.num % to_sec.den) == 0) {
      /* Exact integer ratio: the stamp only carries whole seconds */
      if (atb_Ratio_Apply_u64(to_sec, stamp, &sec)) {
        nsec = 0;
        success = true;
      }
    } else if (stamp_ToTimespec(stamp, to_sec, &sec, &nsec)) {
      /* Non-integer ratio: keep the fractional part */
      success = true;
    }
  } else if (stamp_ToNs(stamp, to_sec, &stamp)) {
    sec = stamp / K_ATB_NS.den;
    nsec = stamp % K_ATB_NS.den;
    success = true;
  }

  if (success) {
    __typeof__(self->tv_sec) casted_sec = (__typeof__(self->tv_sec))sec;
    if ((casted_sec >= 0) && ((uint64_t)casted_sec == sec)) {
      self->tv_sec = casted_sec;
      self->tv_nsec = (__typeof__(self->tv_nsec))nsec;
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
