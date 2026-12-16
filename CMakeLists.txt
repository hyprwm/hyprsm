cmake_minimum_required(VERSION 3.19)

file(READ "${CMAKE_SOURCE_DIR}/VERSION" VER_RAW)
string(STRIP ${VER_RAW} HYPRSM_VERSION)

add_compile_definitions(HYPRSM_VERSION="${HYPRSM_VERSION}")

project(
  hyprsm
  VERSION ${HYPRSM_VERSION}
  DESCRIPTION "A system monitor for Wayland compositors")

include(CTest)
include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
pkg_check_modules(
  deps
  REQUIRED
  IMPORTED_TARGET
  hyprtoolkit>=0.8.0
  hyprutils>=0.14.4
  libdrm
  pixman-1
  xkbcommon)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(
  -Wall
  -Wextra
  -Wno-unused-parameter
  -Wno-unused-value
  -Wno-missing-field-initializers
  -Wpedantic)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

if(CMAKE_BUILD_TYPE MATCHES Debug OR CMAKE_BUILD_TYPE MATCHES DEBUG)
  message(STATUS "Configuring hyprsm in Debug")
  add_compile_definitions(HYPRSM_DEBUG)
  set(BUILD_TESTING ON)
else()
  add_compile_options(-O3)
  message(STATUS "Configuring hyprsm in Release")
  set(BUILD_TESTING OFF)
endif()

# what it's built from. Nix passes these, there's no git there
set(HYPRSM_COMMIT
    ""
    CACHE STRING "The commit hyprsm is built from")
set(HYPRSM_COMMIT_DATE
    ""
    CACHE STRING "The date of the commit hyprsm is built from")

if(HYPRSM_COMMIT STREQUAL "")
  execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE HYPRSM_COMMIT
    OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  execute_process(
    COMMAND git show -s --format=%cs HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE HYPRSM_COMMIT_DATE
    OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
endif()

configure_file(src/BuildInfo.hpp.in ${CMAKE_BINARY_DIR}/generated/BuildInfo.hpp @ONLY)

file(GLOB_RECURSE SRCFILES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(hyprsm ${SRCFILES})

target_include_directories(hyprsm PRIVATE "${CMAKE_BINARY_DIR}/generated")
target_link_libraries(hyprsm PkgConfig::deps)

# Tests
if(BUILD_TESTING)
  enable_testing()

  find_package(GTest CONFIG REQUIRED)
  include(GoogleTest)

  file(GLOB_RECURSE TESTFILES CONFIGURE_DEPENDS "tests/*.cpp")
  list(FILTER SRCFILES EXCLUDE REGEX "src/main.cpp$")

  add_executable(hyprsm_tests ${TESTFILES} ${SRCFILES})
  target_include_directories(hyprsm_tests PRIVATE "./src" "${CMAKE_BINARY_DIR}/generated")
  target_link_libraries(hyprsm_tests PRIVATE GTest::gtest_main PkgConfig::deps)

  gtest_discover_tests(hyprsm_tests)
endif()

install(
  FILES contrib/hyprsm.desktop
  DESTINATION "share/applications")

install(TARGETS hyprsm)
