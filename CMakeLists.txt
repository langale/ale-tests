cmake_minimum_required(VERSION 3.16)
project(ALE_TESTS LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(ALE_TESTS_MAJOR 99)
set(ALE_TESTS_MINOR 99)
set(ALE_TESTS_PATCH 99)
set(ALE_TESTS_VERSION "${ALE_TESTS_MAJOR}.${ALE_TESTS_MINOR}.${ALE_TESTS_PATCH}")

set(ALE_TESTS_DIR ${CMAKE_SOURCE_DIR})
message(STATUS "ALE_TESTS_DIR: ${ALE_TESTS_DIR}")

# ******************************************************************************
# Custom functions

include(CheckCXXCompilerFlag)
include(GNUInstallDirs)

function(add_compile_flag executable flag)
	check_cxx_compiler_flag(${flag} CXX_HAS_FLAG_${flag})
	if (CXX_HAS_FLAG_${flag})
		target_compile_options(${executable} PRIVATE ${flag})
	endif()
endfunction(add_compile_flag)

function(add_link_flag executable flag)
	check_cxx_compiler_flag(${flag} CXX_HAS_FLAG_${flag})
	if (CXX_HAS_FLAG_${flag})
		target_link_options(${executable} PRIVATE ${flag})
	endif()
endfunction(add_link_flag)

function(define_symbol executable symbol)
	target_compile_options(${executable} PRIVATE ${symbol})
endfunction(define_symbol)

function(add_sanitize_option executable option)
	target_compile_options(${executable} PRIVATE -fsanitize=${option})
	target_link_options(${executable} PRIVATE -fsanitize=${option})
endfunction(add_sanitize_option)

function(configure_object executable)
	# executable's properties
	set_target_properties(${executable} PROPERTIES SOVERSION 1)
	set_target_properties(${executable} PROPERTIES LINKER_LANGUAGE CXX)

	# Definitions

	# Warning flags

	add_compile_flag(${executable} -Wall)
	add_compile_flag(${executable} -Wextra)
	add_compile_flag(${executable} -Wshadow)
	add_compile_flag(${executable} -Wnon-virtual-dtor)
	add_compile_flag(${executable} -Wold-style-cast)
	add_compile_flag(${executable} -Wcast-align)
	add_compile_flag(${executable} -Wunused)
	add_compile_flag(${executable} -Woverloaded-virtual)
	add_compile_flag(${executable} -Wpedantic)
	add_compile_flag(${executable} -Wconversion)
	add_compile_flag(${executable} -Wsign-conversion)
	add_compile_flag(${executable} -Wnull-dereference)
	add_compile_flag(${executable} -Wdouble-promotion)
	#add_compile_flag(${executable} -Wformat=2)
	add_compile_flag(${executable} -Wduplicated-cond)
	add_compile_flag(${executable} -Wduplicated-branches)
	add_compile_flag(${executable} -Wlogical-op)
	add_compile_flag(${executable} -Wuseless-cast)
	add_compile_flag(${executable} -Wrestrict)
	add_compile_flag(${executable} -Wswitch-unreachable)

	# Compile-mode dependent flags

	define_symbol(${executable} -DALE_TESTS_PROJECT_DIRECTORY="${ALE_TESTS_DIR}")
	if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
		add_compile_flag(${executable} -g)
		add_compile_flag(${executable} -Og)
		define_symbol(${executable} -DDEBUG)
		define_symbol(${executable} -D_GLIBCXX_DEBUG)
	elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "DebugWithLogs")
		add_compile_flag(${executable} -g)
		add_compile_flag(${executable} -Og)
		define_symbol(${executable} -DDEBUG)
		define_symbol(${executable} -D_GLIBCXX_DEBUG)
		define_symbol(${executable} -DALE_LOGGING_MESSAGES)
	elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "Profiling")
		add_compile_flag(${executable} -g)
		add_compile_flag(${executable} -pg)
		add_compile_flag(${executable} -fno-omit-frame-pointer)
	else()
		# flags added by default:
		#   -O3
		#   -DNDEBUG
		define_symbol(${executable} -UDEBUG)

		if("${IPO_IS_SUPPORTED}" STREQUAL "YES")
			set_property(TARGET ${executable} PROPERTY INTERPROCEDURAL_OPTIMIZATION True)
		endif()
	endif()

	if (ENABLE_ASAN)
		add_compile_flag(${executable} -fno-omit-frame-pointer)
		add_sanitize_option(${executable} address)
		add_sanitize_option(${executable} undefined)
		add_sanitize_option(${executable} leak)
		add_sanitize_option(${executable} unreachable)
		add_sanitize_option(${executable} null)
	endif()

	# Include paths

	target_include_directories(${executable} PRIVATE ${ALE_DIR})
	target_include_directories(${executable} PRIVATE ${ALE_TESTS_DIR})

endfunction(configure_object)

# ******************************************************************************
# Set default build type

set(default_build_type "Release")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	message(STATUS "Setting build type to '${default_build_type}' as none was specified.")
	set(
		CMAKE_BUILD_TYPE "${default_build_type}"
		CACHE STRING "Choose the type of build."
		FORCE
	)
	# Set the possible values of build type for cmake-gui
	set_property(
		CACHE CMAKE_BUILD_TYPE
		PROPERTY
			STRINGS "Debug" "Release"
	)
endif()

# ******************************************************************************
# Use C++23

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ******************************************************************************
# Path to ALE's directory

if (NOT DEFINED ALE_DIR)
	message(STATUS "ALE's development root directory was not given.")
	message(STATUS "    Note that even if the library is installed in the system, this interpreter")
	message(STATUS "    use 'private' headers of the library, which are not distributed.")
	message(STATUS "    Please, rerun 'cmake' with the location of ALE's development root directory:")
	message(STATUS "        -DALE_DIR=/path/to/ale")
	message(STATUS "    Make sure it is an absolute path!")
	message(FATAL_ERROR "Please, read the last few lines above and follow the instructions given.")
endif()

# ******************************************************************************
# Set libraries names

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
get_filename_component(TESTS_BUILD_DIR "${CMAKE_BINARY_DIR}" NAME)

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
	set(ALE_LIB_NAME ale)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "DebugWithLogs")
	set(ALE_LIB_NAME alelog)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "Profiling")
	set(ALE_LIB_NAME aleprofiling)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "Instrumentation")
	set(ALE_LIB_NAME aleinstrumentation)
else()
	set(ALE_LIB_NAME aleoptimized)
endif()

message(STATUS "Compile against ALE:")
set(ALE_LIB_DIR ${ALE_DIR}/${TESTS_BUILD_DIR}/ale)
message(STATUS "    ALE_DIR:      ${ALE_DIR}")
message(STATUS "    ALE_LIB_DIR:  ${ALE_LIB_DIR}")
message(STATUS "    ALE_LIB_NAME: ${ALE_LIB_NAME}")

# *******************************************************************************
# Build-dependent options

message(STATUS "Build-depdendent options:")

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "DebugWithLogs")
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "Profiling")
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "Instrumentation")
else()
	# IPO: Inter-Procedural Optimization
	include(CheckIPOSupported)
	check_ipo_supported(RESULT IPO_IS_SUPPORTED OUTPUT IPO_CHECK_ERROR)
	message(STATUS "    IPO_IS_SUPPORTED='${IPO_IS_SUPPORTED}'")
	if("${IPO_IS_SUPPORTED}" STREQUAL "YES")
		message(STATUS "    IPO is supported.")
	else()
		message(STATUS "    IPO is not supported.")
		message(STATUS "    Error message: ${IPO_CHECK_ERROR}")
	endif()
endif()

message(STATUS "    Enable ASAN (-DENABLE_ASAN=ON/OFF)? ${ENABLE_ASAN}")

# *******************************************************************************
# Add subdirectories

#add_subdirectory(lexer)
add_subdirectory(parser)
