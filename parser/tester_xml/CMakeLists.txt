cmake_minimum_required(VERSION 3.16)

message(STATUS "=================================")
message(STATUS "Configuring tester from XML files")
message(STATUS "=================================")

include(CheckCXXCompilerFlag)
include(GNUInstallDirs)

project(tester_parser_xml VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")
project(tester_parser_xml DESCRIPTION "XML-based tester for ALE programming language")

# ******************************************************************************

function(configure_tester_executable executable)
	#add_dependencies(${executable} ${ALE_LIB_NAME})

	message(STATUS "ALE_TESTS_ROOT_DIRECTORY_PARSER=${ALE_TESTS_DIR}/parser")
	define_symbol(${executable} -DALE_TESTS_ROOT_DIRECTORY_PARSER="${ALE_TESTS_DIR}/parser")

	target_link_libraries(${executable} pugixml::pugixml)
	
	message(STATUS "Link library: ${ALE_LIB_DIR}/lib${ALE_LIB_NAME}.so")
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

file(GLOB_RECURSE TESTER_SOURCES ${ALE_TESTS_DIR}/parser/tester_xml/src/*)

add_executable(tester_parser_xml ${TESTER_SOURCES})
configure_tester_executable(tester_parser_xml)
