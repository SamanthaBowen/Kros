cmake_minimum_required(VERSION 3.10)

get_filename_component(UNICORN_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_openvr"
	
	# Download
	GIT_SUBMODULES openvr
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/openvr"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${UNICORN_CMAKE_TOOLCHAIN_FILE}" "-DBUILD_SHARED=TRUE"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/openvr"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/openvr/bin/linux64/libopenvr_api.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/openvr"
	INSTALL_COMMAND ":"
)

add_library(openvr_api SHARED IMPORTED)
add_dependencies(openvr_api Project_openvr)
set_property(TARGET openvr_api PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/openvr/bin/linux64/libopenvr_api.so")
