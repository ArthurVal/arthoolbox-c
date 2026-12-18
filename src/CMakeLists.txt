# Copyright 2026 arthoolbox-c contributors
# SPDX-License-Identifier: Apache-2.0

add_subdirectory(atb)

add_executable(${PROJECT_NAME}-print-version print-version.c)

target_link_libraries(${PROJECT_NAME}-print-version
  PRIVATE
  ${PROJECT_NAME}::${PROJECT_NAME}
)
