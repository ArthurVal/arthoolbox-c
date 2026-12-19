add_library(${PROJECT_NAME}
  ratio.c
  time.c
  span/ints.c
  span/string.c
  string.c
  allocator/default.c
)

add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME}
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>

  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
)

target_compile_features(${PROJECT_NAME}
  PUBLIC
    c_std_11
)

target_compile_options(${PROJECT_NAME}
  PRIVATE
    $<$<C_COMPILER_ID:GNU,Clang,AppleClang>:
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wdouble-promotion
      -Wundef
      -Wconversion
    >
    $<$<C_COMPILER_ID:MSVC>:/W4>
)

target_compile_definitions(${PROJECT_NAME}
  PUBLIC
    $<$<STREQUAL:$<TARGET_PROPERTY:${PROJECT_NAME},TYPE>,SHARED_LIBRARY>:${PROJECT_PREFIX}_IS_SHARED>
  PRIVATE
    ${PROJECT_PREFIX}_DO_EXPORT
    # Strict C11 (C_EXTENSIONS OFF below) makes glibc hide POSIX APIs such as
    # nanosleep() (used by time.c): request POSIX.1-2008 explicitly.
    _POSIX_C_SOURCE=200809L
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  C_VISIBILITY_PRESET hidden
  DEBUG_POSTFIX "-debug"
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR}
  # Compile the library as strict C11 (no GNU extensions): the public
  # headers must not rely on GNU extensions such as ', ##__VA_ARGS__' or
  # '__typeof__'.
  C_EXTENSIONS OFF
)

if(${PROJECT_PREFIX}_ENABLE_INSTALL)
  install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Core
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  )

  install(
    EXPORT ${PROJECT_NAME}Core
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
  )
endif()
