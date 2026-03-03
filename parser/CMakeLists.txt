cmake_minimum_required(VERSION 3.16)

message(STATUS "Configuring tests for parser")

function(add_custom_test test_name)
    message(STATUS "    Add test '${test_name}'")
    add_executable(${test_name} ${test_name}.cpp)
    configure_test_executable(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction(add_custom_test)

add_subdirectory(000)
add_subdirectory(001)
add_subdirectory(002)
add_subdirectory(003)
add_subdirectory(004)
add_subdirectory(005)
add_subdirectory(006)
add_subdirectory(007)

add_subdirectory(100)
add_subdirectory(101)

add_subdirectory(200)
add_subdirectory(201)

add_subdirectory(300)
add_subdirectory(301)