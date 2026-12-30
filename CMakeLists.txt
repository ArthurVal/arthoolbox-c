cmake_minimum_required(VERSION 3.15)

project(atb
  VERSION 0.0.1
  DESCRIPTION "C general purpose usefull code lib/snippets"
  LANGUAGES C
)

# PROJECT_PREFIX ##############################################################
# Uppercase prefix used by all CMake options / definitions / ... of this project
string(TOUPPER ${PROJECT_NAME} PROJECT_PREFIX)
string(REPLACE "-" "_" PROJECT_PREFIX ${PROJECT_PREFIX})

# IS_TOP_LEVEL ################################################################
string(COMPARE
  EQUAL "${CMAKE_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}"
  ${PROJECT_PREFIX}_IS_TOP_LEVEL
)

###############################################################################
#                               GLOBAL includes                               #
###############################################################################
# We use install paths CMAKE_INSTALL_* from standard GNU install dirs See:
# https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html
include(GNUInstallDirs)

# cmake_print_variables()
include(CMakePrintHelpers)

# Enables other projects to depend on us, using find_package()
# configure_package_config_file() and write_basic_package_version_file()
include(CMakePackageConfigHelpers)

# Common usefull cmake macros/functions...
include(cmake/common.cmake)

if(${PROJECT_PREFIX}_IS_TOP_LEVEL)
  common_disable_in_src_builds()
endif()

###############################################################################
#                            GLOBAL USEFULL OPTIONS                           #
###############################################################################
# Dump PROJECT related infos
cmake_print_variables(PROJECT_NAME)
cmake_print_variables(PROJECT_PREFIX)
cmake_print_variables(PROJECT_DESCRIPTION)
cmake_print_variables(PROJECT_VERSION)

# C STANDARD ################################################################
set(CMAKE_C_STANDARD 11)
cmake_print_variables(CMAKE_C_STANDARD)

set(CMAKE_C_STANDARD_REQUIRED True)
cmake_print_variables(CMAKE_C_STANDARD_REQUIRED)

# CMAKE_INSTALL_PREFIX ########################################################
# Just print it for the user, do not enforce it since default value is GOOD
cmake_print_variables(CMAKE_INSTALL_PREFIX)

# BUILD_TYPE ##################################################################
if(${PROJECT_PREFIX}_IS_TOP_LEVEL)
  common_warn_build_type(DEFAULT Release)
endif()
cmake_print_variables(CMAKE_BUILD_TYPE)

# BUILD_SHARED_LIBS ###########################################################
# When not defined, add a hint to user that this exists (already OFF by default)
if(${PROJECT_PREFIX}_IS_TOP_LEVEL AND NOT DEFINED BUILD_SHARED_LIBS)
  message(STATUS "BUILD_SHARED_LIBS not defined -> defaulting to OFF")
  option(BUILD_SHARED_LIBS "Create shared libs (.so/.dll)" OFF)
endif()
cmake_print_variables(BUILD_SHARED_LIBS)

###############################################################################
#                           PROJET SPECIFIC OPTIONS                           #
###############################################################################
# ENABLE_TESTING ##############################################################
# We create a single value independent of BUILD_TESTING in case we want to
# enable the unit tests only for this package. BUILD_TESTING enables unit tests
# globally.
set(_default_testing OFF)
if(${PROJECT_PREFIX}_IS_TOP_LEVEL AND BUILD_TESTING)
  set(_default_testing ON)
endif()

option(${PROJECT_PREFIX}_ENABLE_TESTING
  "Enable unittests for project \"${PROJECT_PREFIX}\""
  ${_default_testing}
)
cmake_print_variables(${PROJECT_PREFIX}_ENABLE_TESTING)

option(${PROJECT_PREFIX}_ENABLE_SANITIZERS
  "Enable AddressSanitizer and UndefinedBehaviorSanitizer for development"
  OFF
)

# ENABLE_INSTALL ##############################################################
option(${PROJECT_PREFIX}_ENABLE_INSTALL
  "Generate install target for \"${PROJECT_PREFIX}\""
  ${${PROJECT_PREFIX}_IS_TOP_LEVEL}
)
cmake_print_variables(${PROJECT_PREFIX}_ENABLE_INSTALL)

###############################################################################
#                                 CONFIG FILES                                #
###############################################################################
configure_file(
  "${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME}/config.h.in"
  "${PROJECT_BINARY_DIR}/include/${PROJECT_NAME}/config.h"
  @ONLY
)

configure_file(
  "${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME}/export.h.in"
  "${PROJECT_BINARY_DIR}/include/${PROJECT_NAME}/export.h"
  @ONLY
)

###############################################################################
#                                    BUILD                                    #
###############################################################################
add_subdirectory(src)

###############################################################################
#                                  UNIT TESTS                                 #
###############################################################################
if(${PROJECT_PREFIX}_ENABLE_TESTING)
  message(STATUS "${PROJECT_PREFIX} Unit-tests: ENABLED")
  if(NOT CMAKE_CROSSCOMPILING)
    enable_testing()
    add_subdirectory(tests)
  else()
    message(WARNING
      "${PROJECT_PREFIX} Unit-tests: SKIPPED -> Cross compilation enabled"
    )
  endif()
else()
  message(STATUS "${PROJECT_PREFIX} Unit-tests: DISABLED")
endif()


###############################################################################
#                                   INSTALL                                   #
###############################################################################
if(${PROJECT_PREFIX}_ENABLE_INSTALL)
  install(
    DIRECTORY
      "${PROJECT_SOURCE_DIR}/include/"
      "${PROJECT_BINARY_DIR}/include/"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    PATTERN "*.in" EXCLUDE
  )

  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
  )

  configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/Config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
  )

  install(
    FILES
      "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
      "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
  )
endif()
