cmake_minimum_required(VERSION 4.2)

set(deps "${CMAKE_CURRENT_SOURCE_DIR}/dependency")
set(src "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(include "${CMAKE_CURRENT_SOURCE_DIR}/include")

project(TXCSL)

include("${CMAKE_CURRENT_SOURCE_DIR}/add_txlib.cmake")

# dependencies
tx_add_txlib(
	LOCAL_DIR
		/home/TX_Jerry/temp/TXLibBranchMain/TXLib
	COMPONENTS
		TXMath
		TXData
		TXUtility
)
set(CMakeUtils "${TXLib_SOURCE_DIR}/TXCMakeUtils")

include("${CMakeUtils}/optimization.cmake")
include("${CMakeUtils}/link_dir_to_bin.cmake")

add_library(TXCSL STATIC
	"${include}/impl/csl/definition.hpp"
	"${include}/impl/csl/compiler.hpp"
	"${include}/impl/csl/evaluator.hpp"

	"${include}/impl/csl/compiler_bracket_parser.hpp"
	"${include}/impl/csl/compiler_tokenlizer.hpp"
	"${include}/impl/csl/compiler_codegen.hpp"

	"${src}/compiler.cpp"
	"${src}/compiler_tokenlizer.cpp"
	"${src}/compiler_codegen.cpp"
)
target_include_directories(TXCSL PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
	PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# project settings
target_compile_features(TXCSL PUBLIC cxx_std_23)

# dependencies
target_link_libraries(TXCSL PUBLIC
	TXMath
	TXData
	TXUtility
)

# optimization
tx_add_release_ops(TXCSL)

if(NOT ${CMAKE_CURRENT_SOURCE_DIR} STREQUAL ${CMAKE_SOURCE_DIR})
	set(TXLib_SOURCE_DIR "${TXLib_SOURCE_DIR}" PARENT_SCOPE)
endif()