#include "atb/time.h"

#include <assert.h>
#include <stdlib.h> /* labs */

#include "atb/ints.h"

static uint64_t findGCD_u64(uint64_t a, uint64_t b) {
  uint64_t tmp = 0;

  /* Euclid 's algorithm to find the GCD between a and b */
  /* https://en.wikipedia.org/wiki/Euclidean_algorithm */
  while (b != 0) {
    tmp = b;
    b = a % b;
    a = tmp;
  }

  return a;
}

static bool stamp_ToNs(uint64_t stamp, struct atb_Ratio to_sec,
                       uint64_t *const dest) {
  assert(to_sec.den != 0);
  assert(dest != NULL);

  /* Convert `to_sec` into a nanoseconds ratio (num * 10^9 / den) using 64-bit
   * arithmetic: ratio elements are uint32_t, so `num * 10^9` always fits in
   * an uint64_t (the previous uint32_t computation overflowed whenever
   * num >= 5, e.g. 5 ms). The ratio is then reduced by its gcd to avoid
   * premature overflows when applied to `stamp`.
   */
  uint64_t ns_num = 0;
  uint64_t ns_den = to_sec.den;

  bool success = atb_Mul_Safely_u64(to_sec.num, K_ATB_NS.den, &ns_num);

  if (success) {
    const uint64_t gcd = findGCD_u64(ns_num, ns_den);
    ns_num /= gcd;
    ns_den /= gcd;

    /* total_ns = stamp * ns_num / ns_den */
    if (atb_Mul_Safely_u64(stamp, ns_num, &stamp)) {
      stamp /= ns_den;
    } else {
      success = atb_Mul_Safely_u64(stamp / ns_den, ns_num, &stamp);
    }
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
