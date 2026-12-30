/**
 * \file
 * \brief Eight-byte error encoding, independent of host layout and byte order.
 */
#pragma once

#include "atb/error.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Number of octets occupied by one encoded error.
#define K_ATB_ERROR_SERIALIZED_SIZE 8u

/**
 * \brief Write the packed category and code, most significant byte first.
 * \param[in] err Value to encode.
 * \param[out] dest Destination. Only the first eight bytes are written.
 * \param[in] size Available bytes in \a dest.
 * \return False for a NULL or short buffer, leaving it untouched.
 */
static inline bool atb_Error_Serialize(struct atb_Error err, uint8_t *dest,
                                       size_t size) {
  if (dest == NULL || size < K_ATB_ERROR_SERIALIZED_SIZE) return false;
  uint64_t value = atb_Error_ToU64(err);
  for (size_t i = K_ATB_ERROR_SERIALIZED_SIZE; i > 0; --i) {
    dest[i - 1] = (uint8_t)value;
    value >>= 8;
  }
  return true;
}

/**
 * \brief Decode one big-endian error from the start of a buffer.
 * \param[in] src Source bytes. Bytes after the eighth are ignored.
 * \param[in] size Available bytes in \a src.
 * \param[out] err Decoded value. Left unchanged on failure.
 * \return False for a NULL pointer or short input, true otherwise.
 */
static inline bool atb_Error_Deserialize(const uint8_t *src, size_t size,
                                         struct atb_Error *err) {
  if (src == NULL || err == NULL || size < K_ATB_ERROR_SERIALIZED_SIZE)
    return false;
  uint64_t value = 0;
  for (size_t i = 0; i < K_ATB_ERROR_SERIALIZED_SIZE; ++i) {
    value = (value << 8) | src[i];
  }
  *err = atb_Error_FromU64(value);
  return true;
}

#if defined(__cplusplus)
}
#endif
