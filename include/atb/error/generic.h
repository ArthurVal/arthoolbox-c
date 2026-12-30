/** \file
 *  \brief Generic error codes and assignment.
 */
#pragma once

#include "atb/error.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Category for generic errors.
#define K_ATB_ERROR_GENERIC UINT32_C(1)

/**
 * \brief Expand \a DO once per distinct generic error code.
 *
 * \param[in] DO Macro receiving the unprefixed name token and numeric value,
 *               starting with DO(SUCCESS, 0). The caller supplies separators.
 *
 * These numbers are part of the serialized format. Assign new values
 * explicitly and never reuse an identifier.
 */
#define ATB_ERROR_X_FOREACH_GENERIC(DO)      \
  DO(SUCCESS, 0)                             \
  DO(INVALID_ARGUMENT, 1)                    \
  DO(NOT_ENOUGH_MEMORY, 2)                   \
  DO(IO_ERROR, 3)                            \
  DO(ADDRESS_FAMILY_NOT_SUPPORTED, 4)        \
  DO(ADDRESS_IN_USE, 5)                      \
  DO(ADDRESS_NOT_AVAILABLE, 6)               \
  DO(ALREADY_CONNECTED, 7)                   \
  DO(ARGUMENT_LIST_TOO_LONG, 8)              \
  DO(ARGUMENT_OUT_OF_DOMAIN, 9)              \
  DO(BAD_ADDRESS, 10)                        \
  DO(BAD_FILE_DESCRIPTOR, 11)                \
  DO(BAD_MESSAGE, 12)                        \
  DO(BROKEN_PIPE, 13)                        \
  DO(CONNECTION_ABORTED, 14)                 \
  DO(CONNECTION_ALREADY_IN_PROGRESS, 15)     \
  DO(CONNECTION_REFUSED, 16)                 \
  DO(CONNECTION_RESET, 17)                   \
  DO(CROSS_DEVICE_LINK, 18)                  \
  DO(DESTINATION_ADDRESS_REQUIRED, 19)       \
  DO(DEVICE_OR_RESOURCE_BUSY, 20)            \
  DO(DIRECTORY_NOT_EMPTY, 21)                \
  DO(EXECUTABLE_FORMAT_ERROR, 22)            \
  DO(FILE_EXISTS, 23)                        \
  DO(FILE_TOO_LARGE, 24)                     \
  DO(FILENAME_TOO_LONG, 25)                  \
  DO(FUNCTION_NOT_SUPPORTED, 26)             \
  DO(HOST_UNREACHABLE, 27)                   \
  DO(IDENTIFIER_REMOVED, 28)                 \
  DO(ILLEGAL_BYTE_SEQUENCE, 29)              \
  DO(INAPPROPRIATE_IO_CONTROL_OPERATION, 30) \
  DO(INTERRUPTED, 31)                        \
  DO(INVALID_SEEK, 32)                       \
  DO(IS_A_DIRECTORY, 33)                     \
  DO(MESSAGE_SIZE, 34)                       \
  DO(NETWORK_DOWN, 35)                       \
  DO(NETWORK_RESET, 36)                      \
  DO(NETWORK_UNREACHABLE, 37)                \
  DO(NO_BUFFER_SPACE, 38)                    \
  DO(NO_CHILD_PROCESS, 39)                   \
  DO(NO_LINK, 40)                            \
  DO(NO_LOCK_AVAILABLE, 41)                  \
  DO(NO_MESSAGE_AVAILABLE, 42)               \
  DO(NO_MESSAGE, 43)                         \
  DO(NO_PROTOCOL_OPTION, 44)                 \
  DO(NO_SPACE_ON_DEVICE, 45)                 \
  DO(NO_SUCH_DEVICE_OR_ADDRESS, 46)          \
  DO(NO_SUCH_DEVICE, 47)                     \
  DO(NO_SUCH_FILE_OR_DIRECTORY, 48)          \
  DO(NO_SUCH_PROCESS, 49)                    \
  DO(NOT_A_DIRECTORY, 50)                    \
  DO(NOT_A_SOCKET, 51)                       \
  DO(NOT_CONNECTED, 52)                      \
  DO(NOT_SUPPORTED, 53)                      \
  DO(OPERATION_CANCELED, 54)                 \
  DO(OPERATION_IN_PROGRESS, 55)              \
  DO(OPERATION_NOT_PERMITTED, 56)            \
  DO(OPERATION_NOT_SUPPORTED, 57)            \
  DO(OPERATION_WOULD_BLOCK, 58)              \
  DO(OWNER_DEAD, 59)                         \
  DO(PERMISSION_DENIED, 60)                  \
  DO(PROTOCOL_ERROR, 61)                     \
  DO(PROTOCOL_NOT_SUPPORTED, 62)             \
  DO(READ_ONLY_FILE_SYSTEM, 63)              \
  DO(RESOURCE_DEADLOCK_WOULD_OCCUR, 64)      \
  DO(RESOURCE_UNAVAILABLE_TRY_AGAIN, 65)     \
  DO(RESULT_OUT_OF_RANGE, 66)                \
  DO(STATE_NOT_RECOVERABLE, 67)              \
  DO(TEXT_FILE_BUSY, 68)                     \
  DO(TIMED_OUT, 69)                          \
  DO(TOO_MANY_FILES_OPEN_IN_SYSTEM, 70)      \
  DO(TOO_MANY_FILES_OPEN, 71)                \
  DO(TOO_MANY_LINKS, 72)                     \
  DO(TOO_MANY_SYMBOLIC_LINK_LEVELS, 73)      \
  DO(VALUE_TOO_LARGE, 74)                    \
  DO(WRONG_PROTOCOL_TYPE, 75)                \
  DO(NO_STREAM_RESOURCES, 76)                \
  DO(NOT_A_STREAM, 77)                       \
  DO(STREAM_TIMEOUT, 78)

#define ATB_INTERNAL_ERROR_GENERIC_ENUM(NAME, VALUE) \
  K_ATB_ERROR_GENERIC_##NAME = VALUE,

/// Portable error conditions. Use atb_Error_SetErrno() for native errors.
typedef enum {
  ATB_ERROR_X_FOREACH_GENERIC(ATB_INTERNAL_ERROR_GENERIC_ENUM)
  /// Deprecated alias for K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE.
  K_ATB_ERROR_GENERIC_NO_MSG_AVAILABLE =
      K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE
} ATB_ERROR_GENERIC;
#undef ATB_INTERNAL_ERROR_GENERIC_ENUM

/**
 * \brief Get the uppercase name without the K_ATB_ERROR_GENERIC_ prefix.
 *
 * \param[in] code Generic code, including the code field of an atb_Error
 *                 whose category is K_ATB_ERROR_GENERIC.
 * \return A string literal such as "INVALID_ARGUMENT", or NULL for an
 *         unknown code. Aliases return the canonical name.
 */
static inline const char *atb_GenericError_ToString(atb_ErrorCode_t code) {
#define ATB_INTERNAL_ERROR_GENERIC_NAME(NAME, VALUE) \
  case K_ATB_ERROR_GENERIC_##NAME:                   \
    return #NAME;

  switch (code) { ATB_ERROR_X_FOREACH_GENERIC(ATB_INTERNAL_ERROR_GENERIC_NAME) }
#undef ATB_INTERNAL_ERROR_GENERIC_NAME
  return NULL;
}

/// Store a generic error unless the destination is ignored.
static inline void atb_GenericError_Set(struct atb_Error *const self,
                                        ATB_ERROR_GENERIC code) {
  atb_Error_Set(self, K_ATB_ERROR_GENERIC, (atb_ErrorCode_t)code);
}

#if defined(__cplusplus)
} /* extern "C" */
#endif
