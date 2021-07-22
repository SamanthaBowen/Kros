cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_abseil-cpp"

	# Download
	GIT_SUBMODULES abseil-cpp
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${KROS_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/abseil-cpp/install"
	CMAKE_CACHE_ARGS "-DABSL_BUILD_DLL:BOOL=ON"
	#CMAKE_CACHE_ARGS "-DABSL_ENABLE_INSTALL:BOOL=ON"
	CMAKE_CACHE_ARGS "-DBUILD_SHARED_LIBS:BOOL=ON"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_internal.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_marshalling.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_reflection.so"
	
	# Install
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/abseil-cpp/install"
)

add_library(absl_flags SHARED IMPORTED)
add_dependencies(absl_flags Project_abseil-cpp)
set_property(TARGET absl_flags PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags.so")

add_library(absl_flags_internal SHARED IMPORTED)
add_dependencies(absl_flags_internal Project_abseil-cpp)
set_property(TARGET absl_flags_internal PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_internal.so")

add_library(absl_flags_marshalling SHARED IMPORTED)
add_dependencies(absl_flags_marshalling Project_abseil-cpp)
set_property(TARGET absl_flags_marshalling PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_marshalling.so")

add_library(absl_flags_reflection SHARED IMPORTED)
add_dependencies(absl_flags_reflection Project_abseil-cpp)
set_property(TARGET absl_flags_reflection PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/abseil-cpp/build/absl/flags/libabsl_flags_reflection.so")
