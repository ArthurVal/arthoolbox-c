/*
 * Copyright 2026 arthoolbox-c contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include "atb/error.h"

#include <assert.h>
#include <errno.h>

/*
 * errno mapping for the GENERIC error category.
 *
 * The ATB_ERROR_GENERIC values are platform-independent (sequential);
 * these functions convert to/from the platform's errno values. Each
 * mapping is guarded by #ifdef so the code compiles on platforms
 * where the corresponding errno macro does not exist (e.g. MSVC).
 *
 * Aliasing rule (FromErrno): some platforms give two errno names the same
 * value (Linux/macOS: EAGAIN == EWOULDBLOCK; Linux: ENOTSUP == EOPNOTSUPP;
 * glibc: EDEADLOCK == EDEADLK). FromErrno is an if-else chain, so the FIRST
 * matching branch wins. Branches are ordered so that the more common POSIX
 * name wins:
 *  - EAGAIN      before EWOULDBLOCK -> RESOURCE_UNAVAILABLE_TRY_AGAIN;
 *  - ENOTSUP     before EOPNOTSUPP  -> NOT_SUPPORTED;
 *  - EDEADLK only (EDEADLOCK has no dedicated code)
 *                                   -> RESOURCE_DEADLOCK_WOULD_OCCUR;
 *  - ENODATA: NO_MESSAGE_AVAILABLE before the DEPRECATED NO_MSG_AVAILABLE.
 * Keep this ordering when adding/reordering branches. ToErrno is not affected
 * (every code maps to exactly one errno macro).
 */

bool atb_GenericError_ToErrno(ATB_ERROR_GENERIC code, int *const dest) {
  assert(dest != NULL);

  switch (code) {
    case K_ATB_ERROR_GENERIC_SUCCESS:
      *dest = 0;
      return true;
#if defined(EAFNOSUPPORT)
    case K_ATB_ERROR_GENERIC_ADDRESS_FAMILY_NOT_SUPPORTED:
      *dest = EAFNOSUPPORT;
      return true;
#endif
#if defined(EADDRINUSE)
    case K_ATB_ERROR_GENERIC_ADDRESS_IN_USE:
      *dest = EADDRINUSE;
      return true;
#endif
#if defined(EADDRNOTAVAIL)
    case K_ATB_ERROR_GENERIC_ADDRESS_NOT_AVAILABLE:
      *dest = EADDRNOTAVAIL;
      return true;
#endif
#if defined(EISCONN)
    case K_ATB_ERROR_GENERIC_ALREADY_CONNECTED:
      *dest = EISCONN;
      return true;
#endif
#if defined(E2BIG)
    case K_ATB_ERROR_GENERIC_ARGUMENT_LIST_TOO_LONG:
      *dest = E2BIG;
      return true;
#endif
#if defined(EDOM)
    case K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN:
      *dest = EDOM;
      return true;
#endif
#if defined(EFAULT)
    case K_ATB_ERROR_GENERIC_BAD_ADDRESS:
      *dest = EFAULT;
      return true;
#endif
#if defined(EBADF)
    case K_ATB_ERROR_GENERIC_BAD_FILE_DESCRIPTOR:
      *dest = EBADF;
      return true;
#endif
#if defined(EBADMSG)
    case K_ATB_ERROR_GENERIC_BAD_MESSAGE:
      *dest = EBADMSG;
      return true;
#endif
#if defined(EPIPE)
    case K_ATB_ERROR_GENERIC_BROKEN_PIPE:
      *dest = EPIPE;
      return true;
#endif
#if defined(ECONNABORTED)
    case K_ATB_ERROR_GENERIC_CONNECTION_ABORTED:
      *dest = ECONNABORTED;
      return true;
#endif
#if defined(EALREADY)
    case K_ATB_ERROR_GENERIC_CONNECTION_ALREADY_IN_PROGRESS:
      *dest = EALREADY;
      return true;
#endif
#if defined(ECONNREFUSED)
    case K_ATB_ERROR_GENERIC_CONNECTION_REFUSED:
      *dest = ECONNREFUSED;
      return true;
#endif
#if defined(ECONNRESET)
    case K_ATB_ERROR_GENERIC_CONNECTION_RESET:
      *dest = ECONNRESET;
      return true;
#endif
#if defined(EXDEV)
    case K_ATB_ERROR_GENERIC_CROSS_DEVICE_LINK:
      *dest = EXDEV;
      return true;
#endif
#if defined(EDESTADDRREQ)
    case K_ATB_ERROR_GENERIC_DESTINATION_ADDRESS_REQUIRED:
      *dest = EDESTADDRREQ;
      return true;
#endif
#if defined(EBUSY)
    case K_ATB_ERROR_GENERIC_DEVICE_OR_RESOURCE_BUSY:
      *dest = EBUSY;
      return true;
#endif
#if defined(ENOTEMPTY)
    case K_ATB_ERROR_GENERIC_DIRECTORY_NOT_EMPTY:
      *dest = ENOTEMPTY;
      return true;
#endif
#if defined(ENOEXEC)
    case K_ATB_ERROR_GENERIC_EXECUTABLE_FORMAT_ERROR:
      *dest = ENOEXEC;
      return true;
#endif
#if defined(EEXIST)
    case K_ATB_ERROR_GENERIC_FILE_EXISTS:
      *dest = EEXIST;
      return true;
#endif
#if defined(EFBIG)
    case K_ATB_ERROR_GENERIC_FILE_TOO_LARGE:
      *dest = EFBIG;
      return true;
#endif
#if defined(ENAMETOOLONG)
    case K_ATB_ERROR_GENERIC_FILENAME_TOO_LONG:
      *dest = ENAMETOOLONG;
      return true;
#endif
#if defined(ENOSYS)
    case K_ATB_ERROR_GENERIC_FUNCTION_NOT_SUPPORTED:
      *dest = ENOSYS;
      return true;
#endif
#if defined(EHOSTUNREACH)
    case K_ATB_ERROR_GENERIC_HOST_UNREACHABLE:
      *dest = EHOSTUNREACH;
      return true;
#endif
#if defined(EIDRM)
    case K_ATB_ERROR_GENERIC_IDENTIFIER_REMOVED:
      *dest = EIDRM;
      return true;
#endif
#if defined(EILSEQ)
    case K_ATB_ERROR_GENERIC_ILLEGAL_BYTE_SEQUENCE:
      *dest = EILSEQ;
      return true;
#endif
#if defined(ENOTTY)
    case K_ATB_ERROR_GENERIC_INAPPROPRIATE_IO_CONTROL_OPERATION:
      *dest = ENOTTY;
      return true;
#endif
#if defined(EINTR)
    case K_ATB_ERROR_GENERIC_INTERRUPTED:
      *dest = EINTR;
      return true;
#endif
#if defined(EINVAL)
    case K_ATB_ERROR_GENERIC_INVALID_ARGUMENT:
      *dest = EINVAL;
      return true;
#endif
#if defined(ESPIPE)
    case K_ATB_ERROR_GENERIC_INVALID_SEEK:
      *dest = ESPIPE;
      return true;
#endif
#if defined(EIO)
    case K_ATB_ERROR_GENERIC_IO_ERROR:
      *dest = EIO;
      return true;
#endif
#if defined(EISDIR)
    case K_ATB_ERROR_GENERIC_IS_A_DIRECTORY:
      *dest = EISDIR;
      return true;
#endif
#if defined(EMSGSIZE)
    case K_ATB_ERROR_GENERIC_MESSAGE_SIZE:
      *dest = EMSGSIZE;
      return true;
#endif
#if defined(ENETDOWN)
    case K_ATB_ERROR_GENERIC_NETWORK_DOWN:
      *dest = ENETDOWN;
      return true;
#endif
#if defined(ENETRESET)
    case K_ATB_ERROR_GENERIC_NETWORK_RESET:
      *dest = ENETRESET;
      return true;
#endif
#if defined(ENETUNREACH)
    case K_ATB_ERROR_GENERIC_NETWORK_UNREACHABLE:
      *dest = ENETUNREACH;
      return true;
#endif
#if defined(ENOBUFS)
    case K_ATB_ERROR_GENERIC_NO_BUFFER_SPACE:
      *dest = ENOBUFS;
      return true;
#endif
#if defined(ECHILD)
    case K_ATB_ERROR_GENERIC_NO_CHILD_PROCESS:
      *dest = ECHILD;
      return true;
#endif
#if defined(ENOLINK)
    case K_ATB_ERROR_GENERIC_NO_LINK:
      *dest = ENOLINK;
      return true;
#endif
#if defined(ENOLCK)
    case K_ATB_ERROR_GENERIC_NO_LOCK_AVAILABLE:
      *dest = ENOLCK;
      return true;
#endif
#if defined(ENODATA)
    case K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE:
      *dest = ENODATA;
      return true;
#endif
#if defined(ENOMSG)
    case K_ATB_ERROR_GENERIC_NO_MESSAGE:
      *dest = ENOMSG;
      return true;
#endif
#if defined(ENOPROTOOPT)
    case K_ATB_ERROR_GENERIC_NO_PROTOCOL_OPTION:
      *dest = ENOPROTOOPT;
      return true;
#endif
#if defined(ENOSPC)
    case K_ATB_ERROR_GENERIC_NO_SPACE_ON_DEVICE:
      *dest = ENOSPC;
      return true;
#endif
#if defined(ENXIO)
    case K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE_OR_ADDRESS:
      *dest = ENXIO;
      return true;
#endif
#if defined(ENODEV)
    case K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE:
      *dest = ENODEV;
      return true;
#endif
#if defined(ENOENT)
    case K_ATB_ERROR_GENERIC_NO_SUCH_FILE_OR_DIRECTORY:
      *dest = ENOENT;
      return true;
#endif
#if defined(ESRCH)
    case K_ATB_ERROR_GENERIC_NO_SUCH_PROCESS:
      *dest = ESRCH;
      return true;
#endif
#if defined(ENOTDIR)
    case K_ATB_ERROR_GENERIC_NOT_A_DIRECTORY:
      *dest = ENOTDIR;
      return true;
#endif
#if defined(ENOTSOCK)
    case K_ATB_ERROR_GENERIC_NOT_A_SOCKET:
      *dest = ENOTSOCK;
      return true;
#endif
#if defined(ENOTCONN)
    case K_ATB_ERROR_GENERIC_NOT_CONNECTED:
      *dest = ENOTCONN;
      return true;
#endif
#if defined(ENOMEM)
    case K_ATB_ERROR_GENERIC_NOT_ENOUGH_MEMORY:
      *dest = ENOMEM;
      return true;
#endif
#if defined(ENOTSUP)
    case K_ATB_ERROR_GENERIC_NOT_SUPPORTED:
      *dest = ENOTSUP;
      return true;
#endif
#if defined(ECANCELED)
    case K_ATB_ERROR_GENERIC_OPERATION_CANCELED:
      *dest = ECANCELED;
      return true;
#endif
#if defined(EINPROGRESS)
    case K_ATB_ERROR_GENERIC_OPERATION_IN_PROGRESS:
      *dest = EINPROGRESS;
      return true;
#endif
#if defined(EPERM)
    case K_ATB_ERROR_GENERIC_OPERATION_NOT_PERMITTED:
      *dest = EPERM;
      return true;
#endif
#if defined(EOPNOTSUPP)
    case K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED:
      *dest = EOPNOTSUPP;
      return true;
#endif
#if defined(EWOULDBLOCK)
    case K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK:
      *dest = EWOULDBLOCK;
      return true;
#endif
#if defined(EOWNERDEAD)
    case K_ATB_ERROR_GENERIC_OWNER_DEAD:
      *dest = EOWNERDEAD;
      return true;
#endif
#if defined(EACCES)
    case K_ATB_ERROR_GENERIC_PERMISSION_DENIED:
      *dest = EACCES;
      return true;
#endif
#if defined(EPROTO)
    case K_ATB_ERROR_GENERIC_PROTOCOL_ERROR:
      *dest = EPROTO;
      return true;
#endif
#if defined(EPROTONOSUPPORT)
    case K_ATB_ERROR_GENERIC_PROTOCOL_NOT_SUPPORTED:
      *dest = EPROTONOSUPPORT;
      return true;
#endif
#if defined(EROFS)
    case K_ATB_ERROR_GENERIC_READ_ONLY_FILE_SYSTEM:
      *dest = EROFS;
      return true;
#endif
#if defined(EDEADLK)
    case K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR:
      *dest = EDEADLK;
      return true;
#endif
#if defined(EAGAIN)
    case K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN:
      *dest = EAGAIN;
      return true;
#endif
#if defined(ERANGE)
    case K_ATB_ERROR_GENERIC_RESULT_OUT_OF_RANGE:
      *dest = ERANGE;
      return true;
#endif
#if defined(ENOTRECOVERABLE)
    case K_ATB_ERROR_GENERIC_STATE_NOT_RECOVERABLE:
      *dest = ENOTRECOVERABLE;
      return true;
#endif
#if defined(ETXTBSY)
    case K_ATB_ERROR_GENERIC_TEXT_FILE_BUSY:
      *dest = ETXTBSY;
      return true;
#endif
#if defined(ETIMEDOUT)
    case K_ATB_ERROR_GENERIC_TIMED_OUT:
      *dest = ETIMEDOUT;
      return true;
#endif
#if defined(ENFILE)
    case K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN_IN_SYSTEM:
      *dest = ENFILE;
      return true;
#endif
#if defined(EMFILE)
    case K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN:
      *dest = EMFILE;
      return true;
#endif
#if defined(EMLINK)
    case K_ATB_ERROR_GENERIC_TOO_MANY_LINKS:
      *dest = EMLINK;
      return true;
#endif
#if defined(ELOOP)
    case K_ATB_ERROR_GENERIC_TOO_MANY_SYMBOLIC_LINK_LEVELS:
      *dest = ELOOP;
      return true;
#endif
#if defined(EOVERFLOW)
    case K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE:
      *dest = EOVERFLOW;
      return true;
#endif
#if defined(EPROTOTYPE)
    case K_ATB_ERROR_GENERIC_WRONG_PROTOCOL_TYPE:
      *dest = EPROTOTYPE;
      return true;
#endif
#if defined(ENODATA)
    case K_ATB_ERROR_GENERIC_NO_MSG_AVAILABLE:
      *dest = ENODATA;
      return true;
#endif
#if defined(ENOSR)
    case K_ATB_ERROR_GENERIC_NO_STREAM_RESOURCES:
      *dest = ENOSR;
      return true;
#endif
#if defined(ENOSTR)
    case K_ATB_ERROR_GENERIC_NOT_A_STREAM:
      *dest = ENOSTR;
      return true;
#endif
#if defined(ETIME)
    case K_ATB_ERROR_GENERIC_STREAM_TIMEOUT:
      *dest = ETIME;
      return true;
#endif
    default:
      return false;
  }
}

bool atb_GenericError_FromErrno(int errno_value,
                                ATB_ERROR_GENERIC *const dest) {
  assert(dest != NULL);

  if (errno_value == 0) {
    *dest = K_ATB_ERROR_GENERIC_SUCCESS;
    return true;
  }
#if defined(EAFNOSUPPORT)
  else if (errno_value == EAFNOSUPPORT) {
    *dest = K_ATB_ERROR_GENERIC_ADDRESS_FAMILY_NOT_SUPPORTED;
    return true;
  }
#endif
#if defined(EADDRINUSE)
  else if (errno_value == EADDRINUSE) {
    *dest = K_ATB_ERROR_GENERIC_ADDRESS_IN_USE;
    return true;
  }
#endif
#if defined(EADDRNOTAVAIL)
  else if (errno_value == EADDRNOTAVAIL) {
    *dest = K_ATB_ERROR_GENERIC_ADDRESS_NOT_AVAILABLE;
    return true;
  }
#endif
#if defined(EISCONN)
  else if (errno_value == EISCONN) {
    *dest = K_ATB_ERROR_GENERIC_ALREADY_CONNECTED;
    return true;
  }
#endif
#if defined(E2BIG)
  else if (errno_value == E2BIG) {
    *dest = K_ATB_ERROR_GENERIC_ARGUMENT_LIST_TOO_LONG;
    return true;
  }
#endif
#if defined(EDOM)
  else if (errno_value == EDOM) {
    *dest = K_ATB_ERROR_GENERIC_ARGUMENT_OUT_OF_DOMAIN;
    return true;
  }
#endif
#if defined(EFAULT)
  else if (errno_value == EFAULT) {
    *dest = K_ATB_ERROR_GENERIC_BAD_ADDRESS;
    return true;
  }
#endif
#if defined(EBADF)
  else if (errno_value == EBADF) {
    *dest = K_ATB_ERROR_GENERIC_BAD_FILE_DESCRIPTOR;
    return true;
  }
#endif
#if defined(EBADMSG)
  else if (errno_value == EBADMSG) {
    *dest = K_ATB_ERROR_GENERIC_BAD_MESSAGE;
    return true;
  }
#endif
#if defined(EPIPE)
  else if (errno_value == EPIPE) {
    *dest = K_ATB_ERROR_GENERIC_BROKEN_PIPE;
    return true;
  }
#endif
#if defined(ECONNABORTED)
  else if (errno_value == ECONNABORTED) {
    *dest = K_ATB_ERROR_GENERIC_CONNECTION_ABORTED;
    return true;
  }
#endif
#if defined(EALREADY)
  else if (errno_value == EALREADY) {
    *dest = K_ATB_ERROR_GENERIC_CONNECTION_ALREADY_IN_PROGRESS;
    return true;
  }
#endif
#if defined(ECONNREFUSED)
  else if (errno_value == ECONNREFUSED) {
    *dest = K_ATB_ERROR_GENERIC_CONNECTION_REFUSED;
    return true;
  }
#endif
#if defined(ECONNRESET)
  else if (errno_value == ECONNRESET) {
    *dest = K_ATB_ERROR_GENERIC_CONNECTION_RESET;
    return true;
  }
#endif
#if defined(EXDEV)
  else if (errno_value == EXDEV) {
    *dest = K_ATB_ERROR_GENERIC_CROSS_DEVICE_LINK;
    return true;
  }
#endif
#if defined(EDESTADDRREQ)
  else if (errno_value == EDESTADDRREQ) {
    *dest = K_ATB_ERROR_GENERIC_DESTINATION_ADDRESS_REQUIRED;
    return true;
  }
#endif
#if defined(EBUSY)
  else if (errno_value == EBUSY) {
    *dest = K_ATB_ERROR_GENERIC_DEVICE_OR_RESOURCE_BUSY;
    return true;
  }
#endif
#if defined(ENOTEMPTY)
  else if (errno_value == ENOTEMPTY) {
    *dest = K_ATB_ERROR_GENERIC_DIRECTORY_NOT_EMPTY;
    return true;
  }
#endif
#if defined(ENOEXEC)
  else if (errno_value == ENOEXEC) {
    *dest = K_ATB_ERROR_GENERIC_EXECUTABLE_FORMAT_ERROR;
    return true;
  }
#endif
#if defined(EEXIST)
  else if (errno_value == EEXIST) {
    *dest = K_ATB_ERROR_GENERIC_FILE_EXISTS;
    return true;
  }
#endif
#if defined(EFBIG)
  else if (errno_value == EFBIG) {
    *dest = K_ATB_ERROR_GENERIC_FILE_TOO_LARGE;
    return true;
  }
#endif
#if defined(ENAMETOOLONG)
  else if (errno_value == ENAMETOOLONG) {
    *dest = K_ATB_ERROR_GENERIC_FILENAME_TOO_LONG;
    return true;
  }
#endif
#if defined(ENOSYS)
  else if (errno_value == ENOSYS) {
    *dest = K_ATB_ERROR_GENERIC_FUNCTION_NOT_SUPPORTED;
    return true;
  }
#endif
#if defined(EHOSTUNREACH)
  else if (errno_value == EHOSTUNREACH) {
    *dest = K_ATB_ERROR_GENERIC_HOST_UNREACHABLE;
    return true;
  }
#endif
#if defined(EIDRM)
  else if (errno_value == EIDRM) {
    *dest = K_ATB_ERROR_GENERIC_IDENTIFIER_REMOVED;
    return true;
  }
#endif
#if defined(EILSEQ)
  else if (errno_value == EILSEQ) {
    *dest = K_ATB_ERROR_GENERIC_ILLEGAL_BYTE_SEQUENCE;
    return true;
  }
#endif
#if defined(ENOTTY)
  else if (errno_value == ENOTTY) {
    *dest = K_ATB_ERROR_GENERIC_INAPPROPRIATE_IO_CONTROL_OPERATION;
    return true;
  }
#endif
#if defined(EINTR)
  else if (errno_value == EINTR) {
    *dest = K_ATB_ERROR_GENERIC_INTERRUPTED;
    return true;
  }
#endif
#if defined(EINVAL)
  else if (errno_value == EINVAL) {
    *dest = K_ATB_ERROR_GENERIC_INVALID_ARGUMENT;
    return true;
  }
#endif
#if defined(ESPIPE)
  else if (errno_value == ESPIPE) {
    *dest = K_ATB_ERROR_GENERIC_INVALID_SEEK;
    return true;
  }
#endif
#if defined(EIO)
  else if (errno_value == EIO) {
    *dest = K_ATB_ERROR_GENERIC_IO_ERROR;
    return true;
  }
#endif
#if defined(EISDIR)
  else if (errno_value == EISDIR) {
    *dest = K_ATB_ERROR_GENERIC_IS_A_DIRECTORY;
    return true;
  }
#endif
#if defined(EMSGSIZE)
  else if (errno_value == EMSGSIZE) {
    *dest = K_ATB_ERROR_GENERIC_MESSAGE_SIZE;
    return true;
  }
#endif
#if defined(ENETDOWN)
  else if (errno_value == ENETDOWN) {
    *dest = K_ATB_ERROR_GENERIC_NETWORK_DOWN;
    return true;
  }
#endif
#if defined(ENETRESET)
  else if (errno_value == ENETRESET) {
    *dest = K_ATB_ERROR_GENERIC_NETWORK_RESET;
    return true;
  }
#endif
#if defined(ENETUNREACH)
  else if (errno_value == ENETUNREACH) {
    *dest = K_ATB_ERROR_GENERIC_NETWORK_UNREACHABLE;
    return true;
  }
#endif
#if defined(ENOBUFS)
  else if (errno_value == ENOBUFS) {
    *dest = K_ATB_ERROR_GENERIC_NO_BUFFER_SPACE;
    return true;
  }
#endif
#if defined(ECHILD)
  else if (errno_value == ECHILD) {
    *dest = K_ATB_ERROR_GENERIC_NO_CHILD_PROCESS;
    return true;
  }
#endif
#if defined(ENOLINK)
  else if (errno_value == ENOLINK) {
    *dest = K_ATB_ERROR_GENERIC_NO_LINK;
    return true;
  }
#endif
#if defined(ENOLCK)
  else if (errno_value == ENOLCK) {
    *dest = K_ATB_ERROR_GENERIC_NO_LOCK_AVAILABLE;
    return true;
  }
#endif
#if defined(ENODATA)
  else if (errno_value == ENODATA) {
    *dest = K_ATB_ERROR_GENERIC_NO_MESSAGE_AVAILABLE;
    return true;
  }
#endif
#if defined(ENOMSG)
  else if (errno_value == ENOMSG) {
    *dest = K_ATB_ERROR_GENERIC_NO_MESSAGE;
    return true;
  }
#endif
#if defined(ENOPROTOOPT)
  else if (errno_value == ENOPROTOOPT) {
    *dest = K_ATB_ERROR_GENERIC_NO_PROTOCOL_OPTION;
    return true;
  }
#endif
#if defined(ENOSPC)
  else if (errno_value == ENOSPC) {
    *dest = K_ATB_ERROR_GENERIC_NO_SPACE_ON_DEVICE;
    return true;
  }
#endif
#if defined(ENXIO)
  else if (errno_value == ENXIO) {
    *dest = K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE_OR_ADDRESS;
    return true;
  }
#endif
#if defined(ENODEV)
  else if (errno_value == ENODEV) {
    *dest = K_ATB_ERROR_GENERIC_NO_SUCH_DEVICE;
    return true;
  }
#endif
#if defined(ENOENT)
  else if (errno_value == ENOENT) {
    *dest = K_ATB_ERROR_GENERIC_NO_SUCH_FILE_OR_DIRECTORY;
    return true;
  }
#endif
#if defined(ESRCH)
  else if (errno_value == ESRCH) {
    *dest = K_ATB_ERROR_GENERIC_NO_SUCH_PROCESS;
    return true;
  }
#endif
#if defined(ENOTDIR)
  else if (errno_value == ENOTDIR) {
    *dest = K_ATB_ERROR_GENERIC_NOT_A_DIRECTORY;
    return true;
  }
#endif
#if defined(ENOTSOCK)
  else if (errno_value == ENOTSOCK) {
    *dest = K_ATB_ERROR_GENERIC_NOT_A_SOCKET;
    return true;
  }
#endif
#if defined(ENOTCONN)
  else if (errno_value == ENOTCONN) {
    *dest = K_ATB_ERROR_GENERIC_NOT_CONNECTED;
    return true;
  }
#endif
#if defined(ENOMEM)
  else if (errno_value == ENOMEM) {
    *dest = K_ATB_ERROR_GENERIC_NOT_ENOUGH_MEMORY;
    return true;
  }
#endif
#if defined(ENOTSUP)
  else if (errno_value == ENOTSUP) {
    *dest = K_ATB_ERROR_GENERIC_NOT_SUPPORTED;
    return true;
  }
#endif
#if defined(ECANCELED)
  else if (errno_value == ECANCELED) {
    *dest = K_ATB_ERROR_GENERIC_OPERATION_CANCELED;
    return true;
  }
#endif
#if defined(EINPROGRESS)
  else if (errno_value == EINPROGRESS) {
    *dest = K_ATB_ERROR_GENERIC_OPERATION_IN_PROGRESS;
    return true;
  }
#endif
#if defined(EPERM)
  else if (errno_value == EPERM) {
    *dest = K_ATB_ERROR_GENERIC_OPERATION_NOT_PERMITTED;
    return true;
  }
#endif
#if defined(EOPNOTSUPP)
  else if (errno_value == EOPNOTSUPP) {
    *dest = K_ATB_ERROR_GENERIC_OPERATION_NOT_SUPPORTED;
    return true;
  }
#endif
#if defined(EOWNERDEAD)
  else if (errno_value == EOWNERDEAD) {
    *dest = K_ATB_ERROR_GENERIC_OWNER_DEAD;
    return true;
  }
#endif
#if defined(EACCES)
  else if (errno_value == EACCES) {
    *dest = K_ATB_ERROR_GENERIC_PERMISSION_DENIED;
    return true;
  }
#endif
#if defined(EPROTO)
  else if (errno_value == EPROTO) {
    *dest = K_ATB_ERROR_GENERIC_PROTOCOL_ERROR;
    return true;
  }
#endif
#if defined(EPROTONOSUPPORT)
  else if (errno_value == EPROTONOSUPPORT) {
    *dest = K_ATB_ERROR_GENERIC_PROTOCOL_NOT_SUPPORTED;
    return true;
  }
#endif
#if defined(EROFS)
  else if (errno_value == EROFS) {
    *dest = K_ATB_ERROR_GENERIC_READ_ONLY_FILE_SYSTEM;
    return true;
  }
#endif
#if defined(EDEADLK)
  else if (errno_value == EDEADLK) {
    *dest = K_ATB_ERROR_GENERIC_RESOURCE_DEADLOCK_WOULD_OCCUR;
    return true;
  }
#endif
#if defined(EAGAIN)
  else if (errno_value == EAGAIN) {
    *dest = K_ATB_ERROR_GENERIC_RESOURCE_UNAVAILABLE_TRY_AGAIN;
    return true;
  }
#endif
/* Checked AFTER EAGAIN on purpose: see the aliasing rule above */
#if defined(EWOULDBLOCK)
  else if (errno_value == EWOULDBLOCK) {
    *dest = K_ATB_ERROR_GENERIC_OPERATION_WOULD_BLOCK;
    return true;
  }
#endif
#if defined(ERANGE)
  else if (errno_value == ERANGE) {
    *dest = K_ATB_ERROR_GENERIC_RESULT_OUT_OF_RANGE;
    return true;
  }
#endif
#if defined(ENOTRECOVERABLE)
  else if (errno_value == ENOTRECOVERABLE) {
    *dest = K_ATB_ERROR_GENERIC_STATE_NOT_RECOVERABLE;
    return true;
  }
#endif
#if defined(ETXTBSY)
  else if (errno_value == ETXTBSY) {
    *dest = K_ATB_ERROR_GENERIC_TEXT_FILE_BUSY;
    return true;
  }
#endif
#if defined(ETIMEDOUT)
  else if (errno_value == ETIMEDOUT) {
    *dest = K_ATB_ERROR_GENERIC_TIMED_OUT;
    return true;
  }
#endif
#if defined(ENFILE)
  else if (errno_value == ENFILE) {
    *dest = K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN_IN_SYSTEM;
    return true;
  }
#endif
#if defined(EMFILE)
  else if (errno_value == EMFILE) {
    *dest = K_ATB_ERROR_GENERIC_TOO_MANY_FILES_OPEN;
    return true;
  }
#endif
#if defined(EMLINK)
  else if (errno_value == EMLINK) {
    *dest = K_ATB_ERROR_GENERIC_TOO_MANY_LINKS;
    return true;
  }
#endif
#if defined(ELOOP)
  else if (errno_value == ELOOP) {
    *dest = K_ATB_ERROR_GENERIC_TOO_MANY_SYMBOLIC_LINK_LEVELS;
    return true;
  }
#endif
#if defined(EOVERFLOW)
  else if (errno_value == EOVERFLOW) {
    *dest = K_ATB_ERROR_GENERIC_VALUE_TOO_LARGE;
    return true;
  }
#endif
#if defined(EPROTOTYPE)
  else if (errno_value == EPROTOTYPE) {
    *dest = K_ATB_ERROR_GENERIC_WRONG_PROTOCOL_TYPE;
    return true;
  }
#endif
#if defined(ENODATA)
  else if (errno_value == ENODATA) {
    *dest = K_ATB_ERROR_GENERIC_NO_MSG_AVAILABLE;
    return true;
  }
#endif
#if defined(ENOSR)
  else if (errno_value == ENOSR) {
    *dest = K_ATB_ERROR_GENERIC_NO_STREAM_RESOURCES;
    return true;
  }
#endif
#if defined(ENOSTR)
  else if (errno_value == ENOSTR) {
    *dest = K_ATB_ERROR_GENERIC_NOT_A_STREAM;
    return true;
  }
#endif
#if defined(ETIME)
  else if (errno_value == ETIME) {
    *dest = K_ATB_ERROR_GENERIC_STREAM_TIMEOUT;
    return true;
  }
#endif
  else {
    return false;
  }
}
