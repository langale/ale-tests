cmake_minimum_required(VERSION 3.16)

message(STATUS "=================================")
message(STATUS "Configuring tester from XML files")
message(STATUS "=================================")

include(CheckCXXCompilerFlag)
include(GNUInstallDirs)

project(tester_xml VERSION "${ALE_MAJOR}.${ALE_MINOR}.${ALE_PATCH}")
project(tester_xml DESCRIPTION "XML-based tester for ALE programming language")

# ******************************************************************************

function(configure_tester_executable executable)
    add_dependencies(${executable} ${ALE_LIB_NAME})

    define_symbol(${executable} -DROOT_DIRECTORY_TESTS_PARSER="${ALE_DIR}/tests/parser")

    target_link_libraries(${executable} pugixml::pugixml)
    target_link_libraries(${executable}	${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so)

    configure_executable(${executable})
endfunction(configure_tester_executable)

# ******************************************************************************

include(FetchContent)
FetchContent_Declare(
    pugixml
    GIT_REPOSITORY https://github.com/zeux/pugixml.git
    GIT_TAG v1.15
)
FetchContent_MakeAvailable(pugixml)

# ******************************************************************************

file(GLOB_RECURSE TESTER_SOURCES ${ALE_DIR}/tests/parser/tester_xml/*)

add_executable(tester_xml ${TESTER_SOURCES})
configure_tester_executable(tester_xml)
