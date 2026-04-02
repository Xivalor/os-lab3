cmake_minimum_required(VERSION 3.10)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../googletest-main" "${CMAKE_CURRENT_BINARY_DIR}/gtest_build")

add_executable(run_tests test_main.cpp ../program/program.cpp)
target_compile_definitions(run_tests PRIVATE UNIT_TESTING)

target_link_libraries(run_tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
