cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_abseil-cpp-shared-bazel"

	DEPENDS Project_abseil-cpp

	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp-shared-bazel"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${KROS_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/abseil-cpp-shared-bazel/install"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp-shared-bazel/build"
	
	# Install
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp-shared-bazel/install"
)
