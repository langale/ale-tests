cmake_minimum_required(VERSION 3.16)

message(STATUS "=======================")
message(STATUS "Configuring lexer tests")
message(STATUS "=======================")

project(lexer_tester VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")
project(lexer_tester DESCRIPTION "Tests for ALE programming language lexer")

find_package(doctest CONFIG REQUIRED)
include(doctest)

add_executable(lexer-test-000 ${ALE_TESTS_DIR}/lexer/test-000.cpp)
target_link_libraries(lexer-test-000 doctest::doctest)
configure_object(lexer-test-000)
doctest_discover_tests(lexer-test-000)
