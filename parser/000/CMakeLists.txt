cmake_minimum_required(VERSION 3.16)

add_executable(test_000 test_000.cpp)
configure_test_executable(test_000)
add_test(NAME test_000 COMMAND test_000)
