cmake_minimum_required(VERSION 3.10)

ExternalProject_Add(
	"Project_FreeImage"
	
	# Download
	DOWNLOAD_DIR "${CMAKE_SOURCE_DIR}/external"
	URL "https://downloads.sourceforge.net/project/freeimage/Source%20Distribution/3.18.0/FreeImage3180.zip"
	TLS_VERIFY true
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/FreeImage"
	CONFIGURE_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Configure-FreeImage.bsh"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/FreeImage"
	BUILD_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Build-FreeImage.bsh"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimage-3.18.0.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimage.a"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimageplus-3.18.0.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimageplus.a"
	
	# Install
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/FreeImage"
	INSTALL_COMMAND ":"
)

add_library(freeimage SHARED IMPORTED)
add_dependencies(freeimage Project_FreeImage)
set_property(TARGET freeimage PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimage-3.18.0.so")

add_library(freeimageplus SHARED IMPORTED)
add_dependencies(freeimageplus Project_FreeImage)
set_property(TARGET freeimageplus PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimageplus-3.18.0.so")
