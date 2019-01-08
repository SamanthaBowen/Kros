cmake_minimum_required(VERSION 3.12)

get_filename_component(UNICORN_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"glslang"
	
	# Download
	GIT_SUBMODULES glslang
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/glslang"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${UNICORN_CMAKE_TOOLCHAIN_FILE}" "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/glslang/install"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/glslang/build"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/glslang/install"
	INSTALL_COMMAND ":"
)
