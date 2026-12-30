add_library(${PROJECT_NAME}
  error/string.c
  logging/level.c
  logging/sink/file.c
  logging/sink/null.c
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

if(${PROJECT_PREFIX}_ENABLE_SANITIZERS)
  if(NOT CMAKE_C_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    message(FATAL_ERROR "ATB sanitizers require GCC or Clang")
  endif()

  # Instrument inline functions in consumers too. The final executable must
  # link the sanitizer runtimes even when atb itself is a static archive.
  target_compile_options(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:-fsanitize=address,undefined>
    $<BUILD_INTERFACE:-fno-omit-frame-pointer>
    $<BUILD_INTERFACE:-fno-sanitize-recover=undefined>
  )
  target_link_options(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:-fsanitize=address,undefined>
  )
endif()

target_compile_definitions(${PROJECT_NAME}
  PUBLIC
    $<$<STREQUAL:$<TARGET_PROPERTY:${PROJECT_NAME},TYPE>,SHARED_LIBRARY>:${PROJECT_PREFIX}_IS_SHARED>
  PRIVATE
    ${PROJECT_PREFIX}_DO_EXPORT
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  C_VISIBILITY_PRESET hidden
  DEBUG_POSTFIX "-debug"
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR}
  COMPATIBLE_INTERFACE_STRING ${PROJECT_VERSION_MAJOR}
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
