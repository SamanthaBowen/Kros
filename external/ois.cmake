cmake_minimum_required(VERSION 3.10)

get_filename_component(UNICORN_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_OIS"
	
	# Download
	GIT_SUBMODULES ois
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/ois"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${UNICORN_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/ois/install"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/ois/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ois/build/libOIS.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/ois"
	INSTALL_COMMAND ":"
)

add_library(OIS SHARED IMPORTED)
add_dependencies(OIS Project_OIS)
set_property(TARGET OIS PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ois/build/libOIS.so")
