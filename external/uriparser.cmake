cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_uriparser"
	
	# Download
	GIT_SUBMODULES uriparser
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/uriparser"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${KROS_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_C_FLAGS=-fPIC"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/uriparser/install"
	CMAKE_ARGS "-DBUILD_SHARED_LIBS=OFF"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/uriparser/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/uriparser/build/liburiparser.a"
	
	# Install
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/uriparser/install"
)

add_library(uriparser STATIC IMPORTED)
add_dependencies(uriparser Project_uriparser)
set_property(TARGET uriparser PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/uriparser/build/liburiparser.a")
