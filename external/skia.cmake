cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_skia"
	
	# Download
	GIT_SUBMODULES skia
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/skia"
	# TODO: Use arguments based on Toolchain settings.
	CONFIGURE_COMMAND gn gen out/${CMAKE_BUILD_TYPE} "--args=is_official_build=true is_component_build=true skia_pdf_subset_harfbuzz=false cc=\"clang\" cxx=\"clang++\""
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/skia"
	BUILD_COMMAND python tools/git-sync-deps && ninja -C out/${CMAKE_BUILD_TYPE}
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/skia/out/${CMAKE_BUILD_TYPE}/libskia.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/skia/out/${CMAKE_BUILD_TYPE}/obj/third_party/skcms/skcms.skcms.o"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/skia/install"
	INSTALL_COMMAND ":"
)

add_library(skia SHARED IMPORTED)
set_target_properties(skia PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/skia/out/${CMAKE_BUILD_TYPE}/libskia.so")
add_dependencies(skia Project_skia)

add_library(skcms STATIC IMPORTED)
set_target_properties(skcms PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/skia/out/${CMAKE_BUILD_TYPE}/obj/third_party/skcms/skcms.skcms.o")
add_dependencies(skcms Project_skia)
