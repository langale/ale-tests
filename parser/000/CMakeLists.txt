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
add_new_test(test_012)
add_new_test(test_013)
add_new_test(test_014)
add_new_test(test_015)
add_new_test(test_016)

add_new_test(test_100)
add_new_test(test_101)
add_new_test(test_102)
add_new_test(test_103)

add_new_test(test_110)

add_new_test(test_900)
add_new_test(test_901)