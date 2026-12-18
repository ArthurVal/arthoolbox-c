add_executable(${PROJECT_NAME}-test
  test_macro.cpp
  test_bits.cpp
  test_list.cpp
  test_array.cpp
  test_compare.cpp
  test_error.cpp
  test_ints.cpp
  test_ratio.cpp
  test_time.cpp
  test_span.cpp
  test_span_ints.cpp
  test_span_string.cpp
  test_string.cpp
  test_allocator.cpp
  test_allocator_default.cpp
  test_functional.cpp
)

target_include_directories(${PROJECT_NAME}-test
  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
)

target_link_libraries(${PROJECT_NAME}-test
  PRIVATE
    ${PROJECT_NAME}::${PROJECT_NAME}
    GTest::gtest
    GTest::gmock_main
)

target_compile_options(${PROJECT_NAME}-test
  PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:
      -Wall
      -Wextra
      -Wshadow
      -Wnon-virtual-dtor
    >
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

target_compile_features(${PROJECT_NAME}-test
  PRIVATE cxx_std_17
)

# Sanitizers (opt-in, see ${PROJECT_PREFIX}_ENABLE_SANITIZERS in
# tests/CMakeLists.txt). GNU/Clang only; MSVC uses different flags.
if(${PROJECT_PREFIX}_ENABLE_SANITIZERS)
  target_compile_options(${PROJECT_NAME}-test
    PRIVATE
      $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-fsanitize=address,undefined>
      $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-fno-omit-frame-pointer>
  )
  target_link_options(${PROJECT_NAME}-test
    PRIVATE
      $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-fsanitize=address,undefined>
  )
endif()

gtest_discover_tests(${PROJECT_NAME}-test)
