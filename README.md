# arthoolbox-c

[![CI (Linux)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-linux.yml/badge.svg)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-linux.yml)
[![CI (macOS)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-macos.yml/badge.svg)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-macos.yml)
[![CI (Windows)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-windows.yml/badge.svg)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci-windows.yml)

A C11 general-purpose toolbox: small, composable building blocks (spans,
intrusive lists, ratios, safe integer arithmetic, string conversion, time
utilities, ...) with no dependencies.

## Modules

| Header | What it provides |
| --- | --- |
| `atb/allocator.h` | Allocator interface (`struct atb_Allocator`) + `atb/allocator/default.h` (malloc-based default) |
| `atb/array.h` | Static C array helpers (iteration, bounds checks) |
| `atb/bits.h` | Bit manipulation macros (set/clear/toggle/test) |
| `atb/compare.h` | Three-way comparison helpers and comparison-function generators |
| `atb/error.h` | `struct atb_Error` (category + code), generic error codes, errno mapping |
| `atb/functional.h` | Callable/closure helpers and boolean-chain evaluation |
| `atb/ints.h` | Overflow-checked integer arithmetic for every int type (`_Safely`, `_Saturate`, ...) |
| `atb/list.h` | Intrusive doubly-linked list |
| `atb/macro.h` | Preprocessor utilities (variadic argument counting, ...) |
| `atb/ratio.h` | Unsigned rational numbers (`struct atb_Ratio`) with checked arithmetic |
| `atb/span.h` | Non-owning views/spans over contiguous memory (generated per type) |
| `atb/span/ints.h` | Integer spans/views + byte-level access (`AsBytes`) |
| `atb/span/string.h` | String views/spans (`atb_StrView` / `atb_StrSpan`) and helpers |
| `atb/string.h` | Integer <-> string conversion, base detection/parsing/formatting |
| `atb/time.h` | `struct timespec` construction/comparison from ratio stamps, retry helper |

## Requirements

- A C11 compiler (GCC, Clang, MSVC — see the CI badges above for current status).
- CMake >= 3.15.
- For the tests only: a C++17 compiler and GTest (fetched automatically, see below).

## Building

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Main options:

| Option | Default | Description |
| --- | --- | --- |
| `ATB_ENABLE_TESTING` | `ON` (top-level) | Build the unit tests (requires GTest) |
| `ATB_ENABLE_INSTALL` | `ON` (top-level) | Generate the install target and package config |
| `ATB_TESTING_GTEST_URL` | empty | GTest archive URL to fetch; when empty, `find_package(GTest REQUIRED)` is used |
| `BUILD_SHARED_LIBS` | `OFF` | Build a shared library instead of a static one |

Running the tests:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DATB_ENABLE_TESTING=ON \
  -DATB_TESTING_GTEST_URL=https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
cmake --build build
ctest --test-dir build --output-on-failure
```

> Tests are run in **Debug** builds: in Release (`NDEBUG`) gtest's
> `EXPECT_DEBUG_DEATH` executes its statement instead of expecting a death,
> and the death tests' statements crash the test binary (pre-existing
> limitation, tracked in the open issues).

Installing and consuming the library:

```sh
cmake --install build --prefix /your/prefix
```

```cmake
find_package(atb CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE atb::atb)
```

## Conventions

- **C11**, no dependencies; public headers are usable from C++ (`extern "C"`).
- **Spans/views are non-owning**: a span is just `{data, size}`; lifetime
  stays with the caller.
- **Errors** are reported through an optional `struct atb_Error *` out-param
  (pass `K_ATB_ERROR_IGNORED` to ignore them). Functions returning `bool`
  leave their output parameters untouched on failure.
- **Preconditions** (non-NULL pointers, valid spans, ...) are enforced with
  `assert()`; a few runtime-checked inputs return
  `K_ATB_ERROR_GENERIC_INVALID_ARGUMENT` instead (documented per function).

## Contributing

Git hooks are managed with [prek](https://github.com/j178/prek), a fast
drop-in replacement for `pre-commit` (the configuration lives in
`.pre-commit-config.yaml` and works with both tools).

```sh
# one-time setup per clone
prek install          # install the git hooks

# run every hook on every file (what CI runs)
prek run --all-files
```

The configured hooks:

- standard hygiene checks (`trailing-whitespace`, `end-of-file-fixer`,
  `check-yaml/json/toml`, `check-merge-conflict`, `mixed-line-ending`, ...);
- **clang-format** with the repository `.clang-format`;
- **addlicense**: automatically adds the Apache-2.0 SPDX header to any
  source file missing one (and fails in CI if one is missing);
- **conventional-pre-commit**: validates commit messages (see below).

### Commit messages

Commits follow [Conventional Commits](https://www.conventionalcommits.org/):

```
<type>(<optional scope>): <description>
```

with `type` one of `feat`, `fix`, `docs`, `style`, `refactor`, `perf`,
`test`, `build`, `ci`, `chore`, `revert`. The commit-msg hook rejects
anything else, and the changelog/release notes are generated from these
messages (see below).

## Versioning & releases

- Versions follow [SemVer](https://semver.org/): `MAJOR.MINOR.PATCH`.
- The version lives in the root `CMakeLists.txt` (`project(atb VERSION ...)`)
  and is released as a git tag `vX.Y.Z` (e.g. `v0.1.0`).
- Changelogs and release notes are generated from the Conventional Commits
  history with [git-cliff](https://git-cliff.org) (configuration: `cliff.toml`):

```sh
git-cliff --latest --strip all     # release notes for the latest tag
git-cliff -o CHANGELOG.md          # regenerate the full changelog
```

### Release procedure

1. Bump `project(atb VERSION ...)` in `CMakeLists.txt` (commit: `chore: release vX.Y.Z`).
2. Regenerate `CHANGELOG.md` with `git-cliff -o CHANGELOG.md` and commit it.
3. Tag the release commit: `git tag vX.Y.Z`.
4. Push the tag: `git push origin vX.Y.Z` — the `Release` workflow
   (`.github/workflows/release.yml`) builds the install trees on Linux
   (x86_64) and macOS (universal arm64 + x86_64), generates the release
   notes with git-cliff and publishes a GitHub release with the artifacts
   attached. Windows artifacts will be added once the MSVC build is green
   (see `ci-windows.yml`).

## License

Apache-2.0 — see [LICENSE](LICENSE). Every source file carries an
`SPDX-License-Identifier: Apache-2.0` header, added and enforced
automatically by the `addlicense` git hook.
