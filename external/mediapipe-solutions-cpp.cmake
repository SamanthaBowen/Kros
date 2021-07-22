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
	BUILD_COMMAND CC=clang CXX=clang "/home/sam/Projects/bazel-4.1.0-dist/output/bazel" build -c opt --define MEDIAPIPE_DISABLE_GPU=1 "mediapipe-solutions:shared_library"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libsolution_base.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libhands.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libshared_library.so"
	
	# Install
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/mediapipe-solutions-cpp"
	INSTALL_COMMAND "${CMAKE_SOURCE_DIR}/build/utils/Copy-BazelBin.bsh"
)

add_library(mediapipe_solutions_solution_base SHARED IMPORTED)
set_target_properties(mediapipe_solutions_solution_base PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libsolution_base.so")
add_dependencies(mediapipe_solutions_solution_base Project_mediapipe-solutions-cpp)

add_library(mediapipe_solutions_hands SHARED IMPORTED)
set_target_properties(mediapipe_solutions_hands PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libhands.so")
add_dependencies(mediapipe_solutions_hands Project_mediapipe-solutions-cpp)

add_library(mediapipe_solutions SHARED IMPORTED)
set_target_properties(mediapipe_solutions PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/mediapipe-solutions-cpp/build/mediapipe-solutions/libshared_library.so")
add_dependencies(mediapipe_solutions Project_mediapipe-solutions-cpp)
