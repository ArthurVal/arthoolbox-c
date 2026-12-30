# arthoolbox-c

[![Linux CI](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml)

ATB is a C11 utility library for working with strings, spans, integers,
time, memory allocation, and logging. 

> [!CAUTION]
> This is currently a WORK IN PROGRESS

## Build

From the repository root, use a C11 compiler and CMake 3.15 or newer.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Run the tests

Tests also require a C++17 compiler and GoogleTest with GoogleMock.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DATB_ENABLE_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Documentation

[Apache License 2.0](LICENSE)
