# Error values

Include `atb/error.h` for the eight-byte category/code pair. Compare values
with `atb_Error_Eq`. A category identifies the domain in which a code
has meaning. Applications can assign their own IDs with `ATB_ERROR_CATEGORY`.
Coordinate those IDs between producers and consumers.

## Categories

| Header                | Category | Meaning               |
|-----------------------|----------|-----------------------|
| `atb/error.h`         | `0`      | Raw signed code       |
| `atb/error/generic.h` | `1`      | Stable ATB conditions |
| `atb/error/errno.h`   | `2`      | Native system codes   |

Use `atb_GenericError_Set` for portable conditions and `atb_Error_SetErrno`
to preserve a native error. A native code requires the source platform's
numbering convention to interpret it.

## Serialization

Both encodings preserve the original category and code.

`atb/error/serialize.h` writes eight bytes in big-endian order, category
first. `atb/error/string.h` formats eight hex digits followed by a colon
and the signed decimal code. For example, `00000001:1` represents
`K_ATB_ERROR_GENERIC_INVALID_ARGUMENT`.

<!-- TODO: When refactoring atb/string, revisit both conversions in
     src/atb/error/string.c and share bounded integer conversion primitives.
     Keep the text format and failure guarantees covered by test_error_string.cpp. -->
