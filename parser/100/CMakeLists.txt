cmake_minimum_required(VERSION 3.16)

SET(test_set_id 100)

function(add_sub_test test_id)
    SET(test_name test_parser_${test_set_id}_${test_id})
    message(STATUS "    Add test '${test_name}'")
    add_executable(${test_name} test_${test_id}.cpp)
    configure_test_executable(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction(add_sub_test)

message(STATUS "Tests for instruction blocks")

add_sub_test(000)
add_sub_test(001)
add_sub_test(00x)
add_sub_test(010)
add_sub_test(01x)
add_sub_test(020)
add_sub_test(021)
add_sub_test(02x)