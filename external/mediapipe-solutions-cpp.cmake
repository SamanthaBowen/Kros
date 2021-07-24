cmake_minimum_required(VERSION 3.10)

ExternalProject_Add(
	"Project_mediapipe-solutions-cpp"
	
	DEPENDS Project_opencv
	
	# Download
	GIT_SUBMODULES mediapipe-solutions-cpp
	
	# Patch
	PATCH_COMMAND git apply "${CMAKE_SOURCE_DIR}/external/mediapipe-solutions-cpp.diff"
	
	# Configure (or, rather, don't)
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/mediapipe-solutions-cpp"
	CONFIGURE_COMMAND ":"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/mediapipe-solutions-cpp"
	BUILD_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Build-MediapipeSolutions.bsh"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libmediapipe_solutions.so"
	
	# Install (or, rather, don't)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/mediapipe-solutions-cpp"
	INSTALL_COMMAND ":"
)

add_library(mediapipe_solutions SHARED IMPORTED)
add_dependencies(mediapipe_solutions Project_mediapipe-solutions-cpp)
set_property(TARGET mediapipe_solutions PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libmediapipe_solutions.so")
