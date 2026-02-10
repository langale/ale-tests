cmake_minimum_required(VERSION 3.16)

function(add_new_test test_name)
    message(STATUS "    Add test '${test_name}'")
    add_executable(${test_name} ${test_name}.cpp)
    configure_test_executable(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction(add_new_test)

add_new_test(test_000)
add_new_test(test_001)
add_new_test(test_002)
add_new_test(test_003)
add_new_test(test_004)
add_new_test(test_005)
add_new_test(test_006)

add_new_test(test_011)
add_new_test(test_013)
