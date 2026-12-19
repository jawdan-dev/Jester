cmake_minimum_required(VERSION 3.29)
project(Jester)

# Configurables.
set(JESTER_SOURCES ${JESTER_SOURCES} PARENT_SCOPE)
set(JESTER_INCLUDE ${JESTER_INCLUDE} PARENT_SCOPE)
set(JESTER_LIBRARIES ${JESTER_LIBRARIES} PARENT_SCOPE)
set(JESTER_LINK_OPTIONS ${JESTER_LINK_OPTIONS} PARENT_SCOPE)
set(JESTER_COMPILE_OPTIONS ${JESTER_COMPILE_OPTIONS} PARENT_SCOPE)
set(JESTER_COMPILE_DEFINITIONS ${JESTER_COMPILE_DEFINITIONS} PARENT_SCOPE)

# Test Guard.
include(CTest)

if(NOT ${BUILD_TESTING})
	message(STATUS "Jester Tests Ignored.")
	return()
endif()

enable_testing()

# The meat.
function(jester_add_test_directory TEST_ROOT_DIR)
	set(INCOMPATIBLE_VERSIONS 98 11 14 17)
	if ((NOT DEFINED CMAKE_CXX_STANDARD) OR (CMAKE_CXX_STANDARD IN_LIST INCOMPATIBLE_VERSIONS))
		set(CMAKE_CXX_STANDARD 20)
	endif()

	file(GLOB_RECURSE TEST_DIRECTORIES CONFIGURE_DEPENDS ${TEST_ROOT_DIR}/*.cpp)

	message(STATUS "Jester Tests Found:")

	foreach(TEST_SOURCE_FILE ${TEST_DIRECTORIES})
		file(RELATIVE_PATH TEST_RELATIVE_PATH ${TEST_ROOT_DIR} ${TEST_SOURCE_FILE})
		string(REGEX REPLACE "\.[a-zA-Z0-9_-]*$" "" TEST_NAME ${TEST_RELATIVE_PATH})
		string(REGEX REPLACE "[^a-zA-Z0-9_]+" "_" TEST_NAME ${TEST_NAME})
		string(TOLOWER ${TEST_NAME} TEST_NAME)
		set(TEST_TARGET "jester_${TEST_NAME}")

		file(GLOB_RECURSE JESTER_INTERNAL_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/source/*.cpp)
		set(JESTER_INTERNAL_INCLUDE ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/include/)

		add_executable(${TEST_TARGET} ${TEST_SOURCE_FILE})

		# Internal setup.
		target_sources(${TEST_TARGET} PRIVATE ${JESTER_INTERNAL_SOURCES})
		target_include_directories(${TEST_TARGET} PRIVATE ${JESTER_INTERNAL_INCLUDE})
		target_link_options(${TEST_TARGET} PRIVATE -Wl,--wrap=main -coverage)
		target_compile_options(${TEST_TARGET} PRIVATE -coverage)

		# External setup.
		if(JESTER_SOURCES)
			target_sources(${TEST_TARGET} PRIVATE ${JESTER_SOURCES})
		endif()

		if(JESTER_INCLUDE)
			target_include_directories(${TEST_TARGET} PRIVATE ${JESTER_INCLUDE})
		endif()

		if(JESTER_LIBRARIES)
			target_link_libraries(${TEST_TARGET} PRIVATE ${JESTER_LIBRARIES})
		endif()

		if(JESTER_LINK_OPTIONS)
			target_link_options(${TEST_TARGET} PRIVATE ${JESTER_LINK_OPTIONS})
		endif()

		if(JESTER_COMPILE_OPTIONS)
			target_compile_options(${TEST_TARGET} PRIVATE ${JESTER_COMPILE_OPTIONS})
		endif()

		if(JESTER_COMPILE_DEFINITIONS)
			target_compile_definitions(${TEST_TARGET} PRIVATE ${JESTER_COMPILE_DEFINITIONS})
		endif()

		# Test.
		add_test(NAME ${TEST_NAME} COMMAND ${TEST_TARGET})
		message(STATUS "  ${TEST_NAME} - ${TEST_RELATIVE_PATH}")
	endforeach()
endfunction()

jester_add_test_directory(${CMAKE_CURRENT_LIST_DIR}/test/)
