cmake_minimum_required(VERSION 3.29)
project(Jester)

# Configurables.
set(JESTER_SOURCES ${JESTER_SOURCES})
set(JESTER_INCLUDE ${JESTER_INCLUDE})
set(JESTER_LIBRARIES ${JESTER_LIBRARIES})
set(JESTER_LINK_OPTIONS ${JESTER_LINK_OPTIONS})
set(JESTER_COMPILE_OPTIONS ${JESTER_COMPILE_OPTIONS})

# Test Guard.
include(CTest)

if(NOT ${BUILD_TESTING})
	message(STATUS "Jester Tests Ignored.")
	return()
endif()

enable_testing()

set(JESTER_INTERNAL_ROOT ${CMAKE_CURRENT_LIST_DIR})

# The meat.
function(jester_add_test_directory TEST_ROOT_DIR)
	file(GLOB_RECURSE TEST_DIRECTORIES CONFIGURE_DEPENDS ${TEST_ROOT_DIR}/*.cpp)

	message(STATUS "Jester Tests Found:")

	foreach(TEST_SOURCE_FILE ${TEST_DIRECTORIES})
		file(RELATIVE_PATH TEST_RELATIVE_PATH ${TEST_ROOT_DIR} ${TEST_SOURCE_FILE})
		string(REGEX REPLACE "\.[a-zA-Z0-9_-]*$" "" TEST_NAME ${TEST_RELATIVE_PATH})
		string(REGEX REPLACE "[^a-zA-Z0-9_]+" "_" TEST_NAME ${TEST_NAME})

		file(GLOB_RECURSE JESTER_INTERNAL_SOURCES CONFIGURE_DEPENDS ${JESTER_INTERNAL_ROOT}/source/*.cpp)
		set(JESTER_INTERNAL_INCLUDE ${JESTER_INTERNAL_ROOT}/include/)

		add_executable(${TEST_NAME} ${TEST_SOURCE_FILE})
		target_sources(${TEST_NAME} PRIVATE ${JESTER_SOURCES} ${JESTER_INTERNAL_SOURCES})
		target_include_directories(${TEST_NAME} PRIVATE ${JESTER_INCLUDE} ${JESTER_INTERNAL_INCLUDE})

		target_link_libraries(${TEST_NAME} PRIVATE ${JESTER_LIBRARIES})
		target_link_options(${TEST_NAME} PRIVATE ${JESTER_LINK_OPTIONS} -Wl,--wrap=main -coverage)
		target_compile_options(${TEST_NAME} PRIVATE ${JESTER_COMPILE_OPTIONS} -coverage)

		add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
		message(STATUS "  ${TEST_NAME} - ${TEST_RELATIVE_PATH}")
	endforeach()
endfunction()

jester_add_test_directory(${CMAKE_CURRENT_LIST_DIR}/test/)