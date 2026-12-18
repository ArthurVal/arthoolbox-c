#pragma once

#include <stdbool.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

/**
 *  \return A 64-bit unsigned mask with bit \a n (in [0, 63]) set to 1.
 *  \note Usable as an integer constant expression (enum, switch,
 *        static_assert).
 */
#define ATB_BIT(n) (UINT64_C(1) << (n))

/**
 *  \return A 64-bit unsigned contiguous bitmask with bits in [\a lo, \a hi]
 *          (inclusive, with 0 <= lo <= hi <= 63) set to 1.
 *
 *  Example: ATB_BITMASK_RANGE(7, 4) -> 0xF0
 *  \note Equivalent to Linux kernel's GENMASK_ULL(hi, lo).
 */
#define ATB_BITMASK_RANGE(hi, lo) \
  (((~UINT64_C(0)) << (lo)) & ((~UINT64_C(0)) >> (63 - (hi))))

/**
 *  \return True when \a value has ALL bits in \a mask set to 1
 *          (note: returns true if mask == 0).
 */
static inline bool atb_Bits_HasAll(uint64_t value, uint64_t mask) {
  return (value & mask) == mask;
}

/**
 *  \return True when \a value has ANY bit in \a mask set to 1.
 */
static inline bool atb_Bits_HasAny(uint64_t value, uint64_t mask) {
  return (value & mask) != UINT64_C(0);
}

/**
 *  \brief Set all bits present in \a mask to 1 inside \a value.
 *
 *  \note The operation is computed in 'uint64_t' (so that narrow masks do
 *        not clobber the upper bits of wider values) and the result is
 *        implicitly converted back to the type of \a value on assignment.
 *        This avoids the GNU '__typeof__' extension.
 *
 *  \note These macros (ATB_BITS_Set/Clear/Toggle) are intended for UNSIGNED
 *        integer \a value types (of at most 64 bits):
 *        - For unsigned types, the conversion back is well-defined (reduced
 *          modulo 2^N), so only the bits of \a value are affected, whatever
 *          its width.
 *        - For signed types, converting a result that does not fit back into
 *          the type of \a value is implementation-defined (C11 6.3.1.3p3),
 *          just as it would be with an explicit '(__typeof__(value))'
 *          cast.
 *        - Since the conversion is now implicit, '-Wconversion' (GCC) /
 *          '-Wimplicit-int-conversion' (Clang) may warn when \a value is
 *          narrower than 64 bits.
 */
#define ATB_BITS_Set(value, mask)                     \
  do {                                                \
    (value) = (uint64_t)((value) | (uint64_t)(mask)); \
  } while (0)

/**
 *  \brief Clear (set to 0) all bits present in \a mask inside \a value.
 *  \note Same requirements as ATB_BITS_Set (unsigned \a value types).
 */
#define ATB_BITS_Clear(value, mask)                    \
  do {                                                 \
    (value) = (uint64_t)((value) & ~(uint64_t)(mask)); \
  } while (0)

/**
 *  \brief Toggle (XOR) all bits present in \a mask inside \a value.
 *  \note Same requirements as ATB_BITS_Set (unsigned \a value types).
 */
#define ATB_BITS_Toggle(value, mask)                  \
  do {                                                \
    (value) = (uint64_t)((value) ^ (uint64_t)(mask)); \
  } while (0)

#if defined(__cplusplus)
} /* extern "C" */
#endif
