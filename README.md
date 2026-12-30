# arthoolbox-c

[![Linux CI](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml)

ATB is a C11 utility library for working with strings, spans, integers,
time, memory allocation, and logging. 

> [!CAUTION]
> This is currently a WORK IN PROGRESS

## Build

With CMake 3.25+, Make, and a C11 compiler, build the optimized library
without tests, GoogleTest, or sanitizers.

```sh
cmake --workflow --preset production
```

Optionally install the library, headers, and CMake package locally.

```sh
cmake --install build/production --prefix "$PWD/build/install"
```

For CMake 3.15–3.24, configure and build manually.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Run the tests

With CMake 3.25+, Make, and a C++17 compiler, configure, build, and run
the tests in one command. The first run downloads GoogleTest 1.17.0.

```sh
cmake --workflow --preset gcc-debug
```

[Presets](CMakePresets.json) use separate directories under `build/`.

| Compiler | Debug | Release | ASan + UBSan |
| --- | --- | --- | --- |
| GCC | `gcc-debug` | `gcc-release` | `gcc-sanitize` |
| Clang | `clang-debug` | `clang-release` | `clang-sanitize` |

Release skips death tests that require assertions. For incremental work,
run individual steps with the same preset name.

```sh
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 4
ctest --preset gcc-debug -R AtbLogging
```

## Documentation

- [Running tests with sanitizers](docs/sanitizers.md)

[Apache License 2.0](LICENSE)
