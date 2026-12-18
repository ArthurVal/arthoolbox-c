# Copyright 2026 arthoolbox-c contributors
# SPDX-License-Identifier: Apache-2.0

###############################################################################
#                               TESTING OPTIONS                               #
###############################################################################
# CXX STANDARD ##############################################################
# We depend on GTest, a C++ lib
enable_language(CXX)

set(CMAKE_CXX_STANDARD 17)
cmake_print_variables(CMAKE_CXX_STANDARD)

set(CMAKE_CXX_STANDARD_REQUIRED True)
cmake_print_variables(CMAKE_CXX_STANDARD_REQUIRED)

# ${PROJECT_PREFIX}_TESTING_GTEST_URL ###############################
# Only when not using find_package...
set(${PROJECT_PREFIX}_TESTING_GTEST_URL ""
  CACHE STRING
  "GTest location that may be fetched (e.g. https://github.com/google/googletest/archive/v1.17.0.zip). By default or when empty, use `find_package(GTest REQUIRED)`. See also ${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH to check the integrity of the fetched archive."
)
cmake_print_variables(${PROJECT_PREFIX}_TESTING_GTEST_URL)

# ${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH ##########################
# The URL above is user-supplied, so no hash is hardcoded: users may pin the
# archive themselves with this variable.
set(${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH ""
  CACHE STRING
  "Optional integrity hash of the archive fetched from ${PROJECT_PREFIX}_TESTING_GTEST_URL, passed verbatim as URL_HASH to FetchContent_Declare (format: <ALGO>=<value>, e.g. SHA256=<hex digest>). When empty, no integrity check is performed on the downloaded archive."
)
cmake_print_variables(${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH)

###############################################################################
#                                 TESTING DEPS                                #
###############################################################################
# GTest #######################################################################
if("${${PROJECT_PREFIX}_TESTING_GTEST_URL}" STREQUAL "")
  message(STATUS "Using GTest installed in the system: ...")
  find_package(GTest REQUIRED)
else()
  message(STATUS "Fetching GTest: ...")

  include(FetchContent)
  # Forward the user-supplied hash as URL_HASH only when non-empty
  set(_gtest_url_hash "")
  if(NOT "${${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH}" STREQUAL "")
    set(_gtest_url_hash URL_HASH "${${PROJECT_PREFIX}_TESTING_GTEST_URL_HASH}")
  endif()
  FetchContent_Declare(googletest
    URL "${${PROJECT_PREFIX}_TESTING_GTEST_URL}"
    ${_gtest_url_hash}
    DOWNLOAD_EXTRACT_TIMESTAMP ON
  )

  # GTest customizations ######################################################
  set(INSTALL_GTEST OFF)
  FetchContent_MakeAvailable(googletest)
endif()

include(GoogleTest)
add_subdirectory(atb)
