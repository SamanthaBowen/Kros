cmake_minimum_required(VERSION 3.12)

ExternalProject_Add(
	"Project_icu4c"
	
	# Download
	DOWNLOAD_DIR "${CMAKE_SOURCE_DIR}/external"
	URL "https://ssl.icu-project.org/files/icu4c/63.1/icu4c-63_1-src.tgz"
	URL_HASH SHA256=05c490b69454fce5860b7e8e2821231674af0a11d7ef2febea9a32512998cb9d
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
