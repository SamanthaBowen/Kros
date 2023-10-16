cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_libancillary"
	
	# Download
	GIT_SUBMODULES libancillary
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/libancillary"
	CONFIGURE_COMMAND ":"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/libancillary"
	BUILD_COMMAND make libancillary.a
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/libancillary/libancillary.a"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/libancillary/install"
	INSTALL_COMMAND ":"
)

add_library(libancillary STATIC IMPORTED)
add_dependencies(libancillary Project_libancillary)
set_property(TARGET libancillary PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/libancillary/libancillary.a")
