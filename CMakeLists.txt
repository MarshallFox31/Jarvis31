cmake_minimum_required(VERSION 3.20)
project(Jarvis31 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(RESOURCES_DIR ${PROJECT_SOURCE_DIR}/resources)



add_subdirectory(jarvis-core)

add_custom_target(copy_resources ALL
	COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_BINARY_DIR}/bin/resources
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${RESOURCES_DIR}
		${CMAKE_BINARY_DIR}/bin/resources
)
