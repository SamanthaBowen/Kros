cmake_minimum_required(VERSION 3.12)

ExternalProject_Add(
	"Project_OIS"
	
	# Download
	GIT_SUBMODULES ois
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/ois"
	CONFIGURE_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Configure-Ois.bsh"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/ois"
	BUILD_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Build-Ois.bsh"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ois/src/.libs/libOIS.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/ois"
	INSTALL_COMMAND ":"
)

add_library(OIS SHARED IMPORTED)
add_dependencies(OIS Project_OIS)
set_property(TARGET OIS PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ois/src/.libs/libOIS.so")
