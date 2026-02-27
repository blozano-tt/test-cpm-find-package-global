# --------------------------------------------------------------------------
# app/CMakeLists.txt
#
# A simple executable that uses lib_a (which in turn uses fmt::fmt).
# --------------------------------------------------------------------------

add_executable(demo main.cpp)

target_link_libraries(demo PRIVATE lib_a)
