cmake_minimum_required(VERSION 3.16)

message(STATUS "=====================")
message(STATUS "Configuring ast tests")
message(STATUS "=====================")

project(ast_tester VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")
project(ast_tester DESCRIPTION "Tests for ALE programming language AST")

set(AST_TESTER_EXE_DIR ${ALE_TESTS_DIR}/${BUILD_TYPE_DIR}/ast)
message(STATUS "    AST_TESTER_EXE_DIR:    ${AST_TESTER_EXE_DIR}")

# ******************************************************************************

function(configure_tester_executable executable)
	define_symbol(${executable} -DALE_AST_TESTS_ROOT_DIRECTORY="${ALE_TESTS_DIR}/ast")

	target_link_libraries(${executable} ${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so)

	configure_object(${executable})
endfunction(configure_tester_executable)

# ******************************************************************************

set(test_set_id ast)
set(test_name test-${test_set_id}-000)

add_executable(${test_name} ${ALE_TESTS_DIR}/ast/test-000.cpp)
configure_tester_executable(${test_name})
