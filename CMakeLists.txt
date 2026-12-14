cmake_minimum_required(VERSION 3.14)
project(lab1_bitarray)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

add_executable(run_tests tests.cpp bitarray.cpp main.cpp)

target_link_libraries(run_tests PRIVATE GTest::gtest_main)
enable_testing()
add_test(NAME BitArrayTests COMMAND run_tests)
