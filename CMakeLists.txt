cmake_minimum_required(VERSION 3.16)
cmake_policy(SET CMP0135 NEW)
project(simulacion-final1 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(simulacion_final1_lib STATIC
  src/client.cpp
  src/contract.cpp
  src/cubicle.cpp
  src/fbmessage.cpp
  src/igmessage.cpp
  src/wamessage.cpp
)

target_include_directories(simulacion_final1_lib PUBLIC
  "${PROJECT_SOURCE_DIR}"
  "${PROJECT_SOURCE_DIR}/include"
)

add_executable(simulacion-final1
  main.cpp
)

target_link_libraries(simulacion-final1 PRIVATE simulacion_final1_lib)

# Place the executable in the project root (source dir) instead of build/Debug (handles multi-config generators)
set_target_properties(simulacion-final1 PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}"
  RUNTIME_OUTPUT_DIRECTORY_DEBUG "${PROJECT_SOURCE_DIR}"
  RUNTIME_OUTPUT_DIRECTORY_RELEASE "${PROJECT_SOURCE_DIR}"
  RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${PROJECT_SOURCE_DIR}"
  RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${PROJECT_SOURCE_DIR}"
)

message("Testing enabled")
enable_testing()

set(GTEST_ROOT "${PROJECT_SOURCE_DIR}/third_party/googletest")
if(NOT EXISTS "${GTEST_ROOT}")
  file(DOWNLOAD
    https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    "${PROJECT_SOURCE_DIR}/third_party/googletest.zip"
    SHOW_PROGRESS
  )
  file(ARCHIVE_EXTRACT INPUT "${PROJECT_SOURCE_DIR}/third_party/googletest.zip" DESTINATION "${PROJECT_SOURCE_DIR}/third_party")
  file(RENAME "${PROJECT_SOURCE_DIR}/third_party/googletest-1.14.0" "${GTEST_ROOT}")
endif()

add_subdirectory("${GTEST_ROOT}" "${CMAKE_BINARY_DIR}/googletest-build")

add_executable(runUnitTest
  unitTest/test.cpp
)

target_include_directories(runUnitTest PRIVATE
  "${PROJECT_SOURCE_DIR}"
  "${PROJECT_SOURCE_DIR}/include"
  "${GTEST_ROOT}/googletest/include"
)

target_link_libraries(runUnitTest PRIVATE simulacion_final1_lib gtest gtest_main)

# Place the test runner in the unitTest folder for convenience
set_target_properties(runUnitTest PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/unitTest"
  RUNTIME_OUTPUT_DIRECTORY_DEBUG "${PROJECT_SOURCE_DIR}/unitTest"
  RUNTIME_OUTPUT_DIRECTORY_RELEASE "${PROJECT_SOURCE_DIR}/unitTest"
  RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${PROJECT_SOURCE_DIR}/unitTest"
  RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${PROJECT_SOURCE_DIR}/unitTest"
)

include(GoogleTest)
gtest_discover_tests(runUnitTest)
add_test(NAME UnitTest COMMAND runUnitTest)

install(TARGETS simulacion-final1 runUnitTest)