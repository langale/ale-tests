cmake_minimum_required(VERSION 3.16)

message(STATUS "=====================")
message(STATUS "Configuring lexer tests")
message(STATUS "=====================")

project(lexer_tester VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")
project(lexer_tester DESCRIPTION "Tests for ALE programming language Lexer")

set(LEXER_TESTER_EXE_DIR ${ALE_TESTS_DIR}/${BUILD_TYPE_DIR}/lexer)
message(STATUS "    LEXER_TESTER_EXE_DIR:    ${LEXER_TESTER_EXE_DIR}")

# ******************************************************************************

function(configure_tester_executable executable)
	define_symbol(${executable} -DALE_LEXER_TESTS_ROOT_DIRECTORY="${ALE_TESTS_DIR}/lexer")

	target_link_libraries(${executable} ${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so)

	configure_object(${executable})
endfunction(configure_tester_executable)

# ******************************************************************************

set(test_set_id lexer)
set(test_name test-${test_set_id}-000)

add_executable(${test_name} ${ALE_TESTS_DIR}/lexer/test-000.cpp)
configure_tester_executable(${test_name})
