# :toolbox: arthoolbox-c :toolbox:

[![Linux CI](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/ArthurVal/arthoolbox-c/actions/workflows/ci.yml)

`arthoolbox-c` is a generic C library containing random usefull modules made
mainly for fun.

> [!CAUTION]
> This is currently a WORK IN PROGRESS

## 📦 Installation

### From Source

<details>

<summary>**Dependencies**</summary>

Build:
- Valid C compiler (tested under GCC & clang)
- [CMake](https://cmake.org/cmake/help/latest/) >= 3.15;

Runtime:
- Lib C

Tests:
- Valid C++ compiler (tested under GCC & clang)
- [googletest](https://github.com/google/googletest) (tested on version 1.17)

</details>

<details>

<summary>**Build**</summary>

This project use [CMake](https://cmake.org/cmake/help/latest/) as build system.

```sh
cmake -S . -B build -D CMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Usefull configuation variables (can be update inside
`<BUILD_DIR>/CMakeCache.txt`):

| **NAME**                 | **DEFAULT**       | **DESCRIPTION**                                       |
|--------------------------|-------------------|-------------------------------------------------------|
| [`CMAKE_BUILD_TYPE`]     | `RELEASE`         | Compilation optimization used                         |
| [`CMAKE_INSTALL_PREFIX`] | `/usr/local`      | Install prefix location                               |
| [`CMAKE_INSTALL_<dir>`]  | `bin`, `lib`, ... | Install directories suffix (using [GNUInstallDirs])   |
| `ATB_ENABLE_INSTALL`     | `ON`              | Enable install                                        |
| `ATB_ENABLE_TESTING`     | `OFF`             | Enable unittests (overwritten by BUILD_TESTING)       |
| `ATB_ENABLE_SANITIZERS`  | `OFF`             | Enable Address/UB Sanitizers                          |
| `ATB_TESTING_GTEST_URL`  | `""`              | GTest URL used to fetch it if not found on the system |

[`CMAKE_BUILD_TYPE`]: https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html
[`CMAKE_INSTALL_PREFIX`]: https://cmake.org/cmake/help/latest/variable/CMAKE_INSTALL_PREFIX.html
[`CMAKE_INSTALL_<dir>`]: https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html#module:GNUInstallDirs
[GNUInstallDirs]: https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html#module:GNUInstallDirs

> [!TIP]
> Some [CMake presets](./CMakePresets.json) are available in order to ease the
> configuration of CMake options.
>
> Example using CMake 3.25+ with workflows:
>
> ```sh
> cmake --workflow --preset production
> ```

</details>

<details>

<summary>**Tests**</summary>

> [!IMPORTANT]
> Unittests **USE** GoogleTest/GoogleMock.
>
> By default, CMake will try to find GTest on your system
> (i.e. `find_package(GTest REQUIRED)`).
>
> If you want to provide a custom GTest version, you can use the
> `ATB_TESTING_GTEST_URL` configuration variable to pin-point to the exact GTest
> URL you want to use. This URL will be fetched, compile and integrated to the
> project using CMake' FetchContent.

```sh
cmake -S . -B build \
    -D CMAKE_BUILD_TYPE=DEBUG \
    -D ATB_ENABLE_TESTING=ON \
    -D ATB_ENABLE_SANITIZERS=ON \
    -D ATB_TESTING_GTEST_URL="https://github.com/google/googletest/archive/v1.17.0.zip" && \
cmake --build build -j && \
ctest --test-dir build --output-on-failure
```

</details>

<details>

<summary>**Install**</summary>

```sh
cmake --build build --target install -j
```

Installation location is set by `CMAKE_INSTALL_PREFIX` (default to `/usr/local`)
and `CMAKE_INSTALL_LIBDIR` (using [GNUInstallDirs]).

You can update those either by:
- (Recommanded) Updating the `CMakeCache.txt` file inside your build directory;
- Specify `-DCMAKE_INSTALL_PREFIX=<PATH TO INSTALL DIR>` during the
  configuration phase (`cmake -B <BUILD_DIR> -S <SRC_DIR>
  -DCMAKE_INSTALL_PREFIX=<PATH TO INSTALL DIR> ...`);


</details>


## 🚀 ATB modules

TODO

## 📝 License

This project is licensed under the [Apache License 2.0](LICENSE) License.
