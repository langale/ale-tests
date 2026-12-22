cmake_minimum_required(VERSION 3.16)

message(STATUS "=================================")
message(STATUS "Configuring parser tests from XML")
message(STATUS "=================================")

project(parser_tester_xml VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")
project(parser_tester_xml DESCRIPTION "XML-based tester for ALE programming language")

set(PARSER_TESTER_XML_EXE_DIR ${ALE_TESTS_DIR}/${BUILD_TYPE_DIR}/parser/tester-xml)
message(STATUS "    PARSER_TESTER_XML_EXE_DIR:    ${PARSER_TESTER_XML_EXE_DIR}")

# ******************************************************************************

function(configure_tester_executable executable)
	define_symbol(${executable} -DALE_PARSER_XML_TESTS_ROOT_DIRECTORY="${ALE_TESTS_DIR}/parser")

	target_link_libraries(${executable} pugixml::pugixml)
	target_link_libraries(${executable} ${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so)

	configure_object(${executable})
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

file(GLOB_RECURSE TESTER_SOURCES ${ALE_TESTS_DIR}/parser/tester-xml/src/*)

add_executable(parser_tester_xml ${TESTER_SOURCES})
configure_tester_executable(parser_tester_xml)
