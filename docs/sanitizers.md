# Running tests with sanitizers

Sanitizers add runtime checks to compiled code. Use them during development
to catch mistakes even when a test produces the expected result.

- [AddressSanitizer (ASan)](https://clang.llvm.org/docs/AddressSanitizer.html)
  detects errors such as accessing memory past an allocation or after freeing
  it. On Linux, leak checking normally runs at process exit.
- [UndefinedBehaviorSanitizer (UBSan)](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html)
  checks operations such as signed overflow, invalid shifts and misaligned
  loads. Unsigned wraparound is defined by C and is outside this check group.

## Run locally

From the repository root, use CMake 3.25 or newer to run the same Clang
workflow as Linux CI. Use `gcc-sanitize` for GCC. Each preset has a separate
build directory so it can cache its own compiler and flags.

```sh
cmake --workflow --preset clang-sanitize
```

Both presets use Debug to keep assertions enabled, fetch GoogleTest 1.17.0,
and enable UBSan stack traces. For incremental builds or to run only the
tests, use the individual steps.

```sh
cmake --preset clang-sanitize
cmake --build --preset clang-sanitize --parallel 2
ctest --preset clang-sanitize
```

## Read a report

Start with the diagnostic and the first stack frame in project code. For a
macro expansion, also check the caller. For example, during setup UBSan reported
an invalid value of 20 for `ATB_SPAN_SHRINK_DIR`. The top frame pointed into
generated span code. The calling test had constructed an out-of-range C++
enum before the assertion it meant to exercise. The invalid-input case now
runs through a C helper.

Rerun one test with verbose output while investigating.

```sh
ctest --preset clang-sanitize -R '^AtbSpanDeathTest[.]Shrink$' -V
```

For ASan reports, compare the failing access with the allocation and free
locations when available. Fix the first failure, rebuild and rerun. Checks
only cover code paths that execute. Keep tests for edge cases such as
incorrect lengths that still fall inside a larger allocation.

If Clang prints addresses without source lines, put `llvm-symbolizer` on
`PATH`. Some distributions install a versioned binary. LeakSanitizer may
fail under a debugger or a sandbox that restricts process inspection.
Run outside the debugger first. GoogleTest discovery also executes the test
binary during the build.

## How CMake enables the checks

The [library target](../src/atb/CMakeLists.txt) gets these options when
`ATB_ENABLE_SANITIZERS` is enabled. It defaults to off.

| Option | Purpose |
| --- | --- |
| `-fsanitize=address,undefined` | Instrument compiled code and link the runtimes into the executable. |
| `-fno-omit-frame-pointer` | Help the runtime reconstruct the call stack. |
| `-fno-sanitize-recover=undefined` | Stop the failing process so CTest and CI see a failure. |

[Compile options](https://cmake.org/cmake/help/latest/command/target_compile_options.html)
instrument each translation unit. [Link options](https://cmake.org/cmake/help/latest/command/target_link_options.html)
let the compiler driver supply the runtime libraries. A static archive has
no final link step of its own.

The options are `PUBLIC` so targets linking ATB in this build also instrument
inline functions from its headers and link the runtimes. GoogleTest itself
does not depend on ATB and keeps its own flags. `BUILD_INTERFACE` keeps these
options out of the installed CMake target. Use an ordinary build for installation
and distribution because the instrumented binaries still need their runtimes
and use extra CPU and memory.
