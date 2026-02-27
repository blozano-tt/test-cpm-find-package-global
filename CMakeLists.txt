cmake_minimum_required(VERSION 3.25)
project(test_cpm_find_package_global LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------------------------------------------------
# This project demonstrates that CPM.cmake DOES support GLOBAL visibility
# for find_package targets via FIND_PACKAGE_ARGUMENTS "GLOBAL".
#
# Structure (mirrors a typical project like tt-umd):
#   third_party/  — CPMAddPackage calls live here
#   lib_a/        — sibling library that depends on the third-party targets
#   app/          — executable that links lib_a
#
# Usage:
#   # 1. Normal CPM download (works everywhere, no system packages needed)
#   cmake -B build
#   cmake --build build
#
#   # 2. Local-packages mode  – proves GLOBAL propagation
#   #    Requires libfmt-dev (or equivalent) installed on the system.
#   cmake -B build -DCPM_USE_LOCAL_PACKAGES=ON
#   cmake --build build
#
#   # 3. Alternative: use CMAKE_FIND_PACKAGE_TARGETS_GLOBAL (zero code changes)
#   cmake -B build -DCPM_USE_LOCAL_PACKAGES=ON \
#                   -DCMAKE_FIND_PACKAGE_TARGETS_GLOBAL=ON
#   cmake --build build
# -----------------------------------------------------------------------

add_subdirectory(third_party)
add_subdirectory(lib_a)
add_subdirectory(app)
