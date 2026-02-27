# --------------------------------------------------------------------------
# lib_a/CMakeLists.txt
#
# A sibling library that depends on fmt::fmt.
# If GLOBAL propagation does NOT work, this target_link_libraries will fail
# because the IMPORTED target from find_package in third_party/ would not
# be visible here.
# --------------------------------------------------------------------------

add_library(lib_a lib_a.cpp)

target_link_libraries(lib_a PUBLIC fmt::fmt)

target_include_directories(lib_a PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
