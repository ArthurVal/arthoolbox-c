#pragma once

#include <assert.h>
#include <inttypes.h> /* PRId32 */
#include <stdbool.h>
#include <stddef.h> /* NULL */
#include <stdint.h>

#include "atb/export.h"

#if defined(__cplusplus)
extern "C" {
#endif

/// Underlying Error Category type
typedef uint8_t atb_ErrorCategory_t;

/// Underlying Error Code type
typedef int32_t atb_ErrorCode_t;

/// Error described using an error code (int) and an error category, use to
/// describe and distinguish code values between different domains.
struct atb_Error {
  atb_ErrorCategory_t category; /*!< Error domain/category */
  atb_ErrorCode_t code;         /*!< Error code */
};

static_assert(sizeof(struct atb_Error) == sizeof(uint64_t), "");

/* Format string helper ****************************************************/

#define K_ATB_FMT_ERROR "{.category=%#.2X, .code=%" PRId32 "}"
/* Cast the category to 'unsigned' so that it matches the %#.2X specifier
 * (uint8_t would otherwise be promoted to 'int'), and the code to 'int32_t' so
 * that it matches PRId32. */
#define ATB_FMT_VA_ARG_ERROR(err)                                              \
  (unsigned)(err).category, (int32_t)(err).code

/* Constant ****************************************************************/

/// Sentinel value used to signal that we wish to ignore an error when calling a
/// function
#define K_ATB_ERROR_IGNORED (struct atb_Error *)NULL

/* Operations **************************************************************/

/**
 *  \return bool True whenever the error is IGNORED. False otherwise.
 *  \important An ignored error is not usable what so ever.
 */
static inline bool atb_Error_IsIgnored(struct atb_Error const *const self);

/* -- Setting **************************************************************/

/**
 *  \brief Set the underlying error to the category/code pair, IFF the error is
 *         not ignored.
 *
 *  \param[in] cat The new category associated to the error code
 *  \param[in] code The corresponding error code of this error
 */
static inline void atb_Error_Set(struct atb_Error *const self,
                                 atb_ErrorCategory_t cat, atb_ErrorCode_t code);

/***************************************************************************/
/*                      PRE-DEFINED Error categories                       */
/***************************************************************************/

/// Raw code error category - Simply output the raw code value as description
#define K_ATB_ERROR_RAW (atb_ErrorCategory_t)(0U)

/// Generic error category - Used to propagate generic error codes (see
/// ATB_ERROR_GENERIC). atb_GenericError_FromErrno() converts a platform
/// errno value into one of these codes.
#define K_ATB_ERROR_GENERIC (atb_ErrorCategory_t)(K_ATB_ERROR_RAW + 1U)

/* RAW - (No category) *******************************************************/

/// Set an atb_Error as RAW error
static inline void atb_RawError_Set(struct atb_Error *const self,
                                    atb_ErrorCode_t code);

/* GENERIC -----------------------------------------------------------------*/

/// List of GENERIC error codes available.
///
/// The values are SEQUENTIAL and platform-INDEPENDENT (they do not map
/// directly onto errno macros anymore, which caused duplicate values on
/// platforms aliasing them - e.g. EAGAIN == EWOULDBLOCK - and failed to
/// compile on platforms missing some macros, e.g. MSVC). Use
/// atb_GenericError_ToErrno()/atb_GenericError_FromErrno() to convert
/// to/from the platform's errno values.
///
/// \warning BREAKING CHANGE (API/ABI): the enumerator values changed and are
///          no longer errno values. Code that compared/assigned
///          K_ATB_ERROR_GENERIC_* against errno (or stored/serialized the raw
///          values) must now go through atb_GenericError_ToErrno() /
///          atb_GenericError_FromErrno(), and binaries built against the old
///          header must be recompiled.
typedef enum {
  K_ATB_ERROR_GENERIC_SUCCESS = 0,                  /* maps to 0 (no error) */
  K_ATB_ERROR_GENERIC_ADDRESS_FAMILY_NOT_SUPPORTED, /* maps to EAFNOSUPPORT */
  K_ATB_ERROR_GENERIC_ADDRESS_IN_USE,               /* maps to EADDRINUSE */
  K_ATB_ERROR_GENERIC_ADDRESS_NOT_AVAILABLE,        /* maps to EADDRNOTAVAIL */
  K_ATB_ERROR_GENERIC_ALREADY_CONNECTED,            /* maps to EISCONN */
  K_ATB_ERROR_GENERIC_ARGUMENT_LIST_TOO_LONG,       /* maps to E2BIG */
  K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN,       /* maps to EDOM */
  K_ATB_ERROR_GENERIC_BAD_ADDRESS,                  /* maps to EFAULT */
  K_ATB_ERROR_GENERIC_BAD_FILE_DESCRIPTOR,          /* maps to EBADF */
  K_ATB_ERROR_GENERIC_BAD_MESSAGE,                  /* maps to EBADMSG */
  K_ATB_ERROR_GENERIC_BROKEN_PIPE,                  /* maps to EPIPE */
  K_ATB_ERROR_GENERIC_CONNECTION_ABORTED,           /* maps to ECONNABORTED */
  K_ATB_ERROR_GENERIC_CONNECTION_ALREADY_IN_PROGRESS, /* maps to EALREADY */
  K_ATB_ERROR_GENERIC_CONNECTION_REFUSED,             /* maps to ECONNREFUSED */
  K_ATB_ERROR_GENERIC_CONNECTION_RESET,               /* maps to ECONNRESET */
  K_ATB_ERROR_GENERIC_CROSS_DEVICE_LINK,              /* maps to EXDEV */
  K_ATB_ERROR_GENERIC_DESTINATION_ADDRESS_REQUIRED,   /* maps to EDESTADDRREQ */
  K_ATB_ERROR_GENERIC_DEVICE_OR_RESOURCE_BUSY,        /* maps to EBUSY */
  K_ATB_ERROR_GENERIC_DIRECTORY_NOT_EMPTY,            /* maps to ENOTEMPTY */
  K_ATB_ERROR_GENERIC_EXECUTABLE_FORMAT_ERROR,        /* maps to ENOEXEC */
  K_ATB_ERROR_GENERIC_FILE_EXISTS,                    /* maps to EEXIST */
  K_ATB_ERROR_GENERIC_FILE_TOO_LARGE,                 /* maps to EFBIG */
  K_ATB_ERROR_GENERIC_FILENAME_TOO_LONG,              /* maps to ENAMETOOLONG */
  K_ATB_ERROR_GENERIC_FUNCTION_NOT_SUPPORTED,         /* maps to ENOSYS */
  K_ATB_ERROR_GENERIC_HOST_UNREACHABLE,               /* maps to EHOSTUNREACH */
  K_ATB_ERROR_GENERIC_IDENTIFIER_REMOVED,             /* maps to EIDRM */
  K_ATB_ERROR_GENERIC_ILLEGAL_BYTE_SEQUENCE,          /* maps to EILSEQ */
  K_ATB_ERROR_GENERIC_INAPPROPRIATE_IO_CONTROL_OPERATION, /* maps to ENOTTY */
  K_ATB_ERROR_GENERIC_INTERRUPTED,                        /* maps to EINTR */
  K_ATB_ERROR_GENERIC_INVALID_ARGUMENT,                   /* maps to EINVAL */
  K_ATB_ERROR_GENERIC_INVALID_SEEK,                       /* maps to ESPIPE */
  K_ATB_ERROR_GENERIC_IO_ERROR,                           /* maps to EIO */
  K_ATB_ERROR_GENERIC_IS_A_DIRECTORY,                     /* maps to EISDIR */
  K_ATB_ERROR_GENERIC_MESSAGE_SIZE,                       /* maps to EMSGSIZE */
  K_ATB_ERROR_GENERIC_NETWORK_DOWN,                       /* maps to ENETDOWN */
  K_ATB_ERROR_GENERIC_NETWORK_RESET,             /* maps to ENETRESET */
  K_ATB_ERROR_GENERIC_NETWORK_UNREACHABLE,       /* maps to ENETUNREACH */
  K_ATB_ERROR_GENERIC_NO_BUFFER_SPACE,           /* maps to ENOBUFS */
  K_ATB_ERROR_GENERIC_NO_CHILD_PROCESS,          /* maps to ECHILD */
  K_ATB_ERROR_GENERIC_NO_LINK,                   /* maps to ENOLINK */
  K_ATB_ERROR_GENERIC_NO_LOCK_AVAILABLE,         /* maps to ENOLCK */
  K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE,      /* maps to ENODATA */
  K_ATB_ERROR_GENERIC_NO_MESSAGE,                /* maps to ENOMSG */
  K_ATB_ERROR_GENERIC_NO_PROTOCOL_OPTION,        /* maps to ENOPROTOOPT */
  K_ATB_ERROR_GENERIC_NO_SPACE_ON_DEVICE,        /* maps to ENOSPC */
  K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE_OR_ADDRESS, /* maps to ENXIO */
  K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE,            /* maps to ENODEV */
  K_ATB_ERROR_GENERIC_NO_SUCH_FILE_OR_DIRECTORY, /* maps to ENOENT */
  K_ATB_ERROR_GENERIC_NO_SUCH_PROCESS,           /* maps to ESRCH */
  K_ATB_ERROR_GENERIC_NOT_A_DIRECTORY,           /* maps to ENOTDIR */
  K_ATB_ERROR_GENERIC_NOT_A_SOCKET,              /* maps to ENOTSOCK */
  K_ATB_ERROR_GENERIC_NOT_CONNECTED,             /* maps to ENOTCONN */
  K_ATB_ERROR_GENERIC_NOT_ENOUGH_MEMORY,         /* maps to ENOMEM */
  K_ATB_ERROR_GENERIC_NOT_SUPPORTED,             /* maps to ENOTSUP */
  K_ATB_ERROR_GENERIC_OPERATION_CANCELED,        /* maps to ECANCELED */
  K_ATB_ERROR_GENERIC_OPERATION_IN_PROGRESS,     /* maps to EINPROGRESS */
  K_ATB_ERROR_GENERIC_OPERATION_NOT_PERMITTED,   /* maps to EPERM */
  K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED,   /* maps to EOPNOTSUPP */
  K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK,     /* maps to EWOULDBLOCK */
  K_ATB_ERROR_GENERIC_OWNER_DEAD,                /* maps to EOWNERDEAD */
  K_ATB_ERROR_GENERIC_PERMISSION_DENIED,         /* maps to EACCES */
  K_ATB_ERROR_GENERIC_PROTOCOL_ERROR,            /* maps to EPROTO */
  K_ATB_ERROR_GENERIC_PROTOCOL_NOT_SUPPORTED,    /* maps to EPROTONOSUPPORT */
  K_ATB_ERROR_GENERIC_READ_ONLY_FILE_SYSTEM,     /* maps to EROFS */
  K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR,  /* maps to EDEADLK */
  K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN, /* maps to EAGAIN */
  K_ATB_ERROR_GENERIC_RESULT_OUT_OF_RANGE,            /* maps to ERANGE */
  K_ATB_ERROR_GENERIC_STATE_NOT_RECOVERABLE, /* maps to ENOTRECOVERABLE */
  K_ATB_ERROR_GENERIC_TEXT_FILE_BUSY,        /* maps to ETXTBSY */
  K_ATB_ERROR_GENERIC_TIMED_OUT,             /* maps to ETIMEDOUT */
  K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN_IN_SYSTEM, /* maps to ENFILE */
  K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN,           /* maps to EMFILE */
  K_ATB_ERROR_GENERIC_TOO_MANY_LINKS,                /* maps to EMLINK */
  K_ATB_ERROR_GENERIC_TOO_MANY_SYMBOLIC_LINK_LEVELS, /* maps to ELOOP */
  K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE,               /* maps to EOVERFLOW */
  K_ATB_ERROR_GENERIC_WRONG_PROTOCOL_TYPE,           /* maps to EPROTOTYPE */

  /* DEPRECATED */
  K_ATB_ERROR_GENERIC_NO_MSG_AVAILABLE,    /* maps to ENODATA */
  K_ATB_ERROR_GENERIC_NO_STREAM_RESOURCES, /* maps to ENOSR */
  K_ATB_ERROR_GENERIC_NOT_A_STREAM,        /* maps to ENOSTR */
  K_ATB_ERROR_GENERIC_STREAM_TIMEOUT,      /* maps to ETIME */
} ATB_ERROR_GENERIC;

/// Set an atb_Error as GENERIC error
static inline void atb_GenericError_Set(struct atb_Error *const self,
                                        ATB_ERROR_GENERIC code);

/**
 *  \brief Convert a GENERIC error code to the platform's errno value
 *
 *  \param[in] code The generic error code to convert
 *  \param[out] dest Ptr to where the errno value is stored
 *
 *  \pre dest != NULL
 *
 *  \return bool True when \a code has an errno equivalent on this platform
 *          (K_ATB_ERROR_GENERIC_SUCCESS maps to 0). False when it has none
 *          (e.g. the platform lacks the corresponding errno macro), with dest
 *          left unchanged.
 */
bool atb_GenericError_ToErrno(ATB_ERROR_GENERIC code,
                              int *const dest) ATB_PUBLIC;

/**
 *  \brief Convert a platform errno value to a GENERIC error code
 *
 *  \param[in] errno_value The errno value to convert (0 means no error)
 *  \param[out] dest Ptr to where the generic error code is stored
 *
 *  \pre dest != NULL
 *
 *  \return bool True when \a errno_value is recognized. False when it has no
 *          GENERIC equivalent, with dest left unchanged.
 *
 *  \note When several errno names share the same value on a platform, the
 *        code of the more common POSIX name is returned:
 *        - EAGAIN (== EWOULDBLOCK) -> RESOURCE_UNAVAILABLE_TRY_AGAIN;
 *        - ENOTSUP (== EOPNOTSUPP) -> NOT_SUPPORTED;
 *        - EDEADLK (== EDEADLOCK)  -> RESOURCE_DEADLOCK_WOULD_OCCUR;
 *        - ENODATA -> NO_MESSAGE_AVAILABLE (never the DEPRECATED
 *          NO_MSG_AVAILABLE).
 *        Hence ToErrno() followed by FromErrno() does NOT round-trip for
 *        OPERATION_WOULD_BLOCK / OPERATION_NOT_SUPPORTED on such platforms.
 */
bool atb_GenericError_FromErrno(int errno_value,
                                ATB_ERROR_GENERIC *const dest) ATB_PUBLIC;

/*****************************************************************************/
/*                         STATIC INLINE DEFINITIONS                         */
/*****************************************************************************/

static inline bool atb_Error_IsIgnored(struct atb_Error const *const self) {
  return self == K_ATB_ERROR_IGNORED;
}

static inline void atb_Error_Set(struct atb_Error *const self,
                                 atb_ErrorCategory_t cat,
                                 atb_ErrorCode_t code) {
  if (!atb_Error_IsIgnored(self)) {
    self->category = cat;
    self->code = code;
  }
}

static inline void atb_RawError_Set(struct atb_Error *const self,
                                    atb_ErrorCode_t code) {
  atb_Error_Set(self, K_ATB_ERROR_RAW, code);
}

static inline void atb_GenericError_Set(struct atb_Error *const self,
                                        ATB_ERROR_GENERIC code) {
  atb_Error_Set(self, K_ATB_ERROR_GENERIC, (atb_ErrorCode_t)code);
}

#if defined(__cplusplus)
} /* extern "C" */
#endif
