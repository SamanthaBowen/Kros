cmake_minimum_required(VERSION 3.10)

ExternalProject_Add(
	"Project_icu4c"
	
	# Download
	DOWNLOAD_DIR "${CMAKE_SOURCE_DIR}/external"
	URL "https://github.com/unicode-org/icu/releases/download/release-65-1/icu4c-65_1-src.tgz"
	URL_HASH SHA256=53e37466b3d6d6d01ead029e3567d873a43a5d1c668ed2278e253b683136d948
	TLS_VERIFY true
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/icu4c"
	CONFIGURE_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/WrapConfigure.bsh" "./configure"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/icu4c/source"
	BUILD_COMMAND "make"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicudata.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicui18n.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicuuc.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/icu4c/source"
	INSTALL_COMMAND ":"
)

add_library(icudata SHARED IMPORTED)
add_dependencies(icudata Project_icu4c)
set_property(TARGET icudata PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicudata.so")

add_library(icui18n SHARED IMPORTED)
add_dependencies(icui18n Project_icu4c)
set_property(TARGET icui18n PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicui18n.so")

add_library(icuuc SHARED IMPORTED)
add_dependencies(icuuc Project_icu4c)
set_property(TARGET icuuc PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/icu4c/source/lib/libicuuc.so")
