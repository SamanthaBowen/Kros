cmake_minimum_required(VERSION 3.10)

set(CMAKE_TOOLCHAIN_FILE "build/utils/kros.toolchain.cmake")
include("build/utils/kros.toolchain.cmake")

include("${CMAKE_ROOT}/Modules/ExternalProject.cmake")

project("Kros" CXX)

option(KROS_WITH_OPENVR "Enable Valve's OpenVR/SteamVR API" OFF)
option(KROS_WITH_MEDIAPIPE "Enable MediaPipe" OFF)

include("external/abseil-cpp.cmake")
include("external/boost.cmake")
include("external/bullet3.cmake")
include("external/freeimage.cmake")
#include("external/glslang.cmake")
#include("external/icu4c.cmake")
include("external/libancillary.cmake")
include("external/ogre.cmake")
include("external/opencv.cmake")
include("external/uriparser.cmake")

# MediaPipe Support
if(KROS_WITH_MEDIAPIPE)
	include("external/skia.cmake")
	include("external/abseil-cpp-shared-bazel.cmake")
	include("external/mediapipe-solutions-cpp.cmake")
	
	add_compile_definitions(KROS_WITH_MEDIAPIPE=1)
endif()

# OpenVR Support
if(KROS_WITH_OPENVR)
	include("external/openvr.cmake")
	
	add_compile_definitions(KROS_WITH_OPENVR=1)
endif()

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-Wno-inconsistent-missing-override)
add_compile_options(-Wno-unqualified-std-cast-call)

# Debug Options
if (CMAKE_BUILD_TYPE EQUAL "Debug")
    add_compile_options(-fsanitize=address)
    add_compile_options(-fno-omit-frame-pointer)
endif (CMAKE_BUILD_TYPE EQUAL "Debug")

add_subdirectory("Kros.Utils")
add_subdirectory("Kros.Core.Common")
add_subdirectory("Kros.Core.Server")
add_subdirectory("Kros.Core.Client")
add_subdirectory("Kros.Aux/Clipboards.Server")
add_subdirectory("Kros.Aux/Editing.Server")
add_subdirectory("Kros.Aux/Geolocation.Server")
add_subdirectory("Kros.Aux/Graphics/Colors.Client")
add_subdirectory("Kros.Aux/Input.Client")
add_subdirectory("Kros.Aux/Input.Test")
add_subdirectory("Kros.Aux/Media.Client")
add_subdirectory("Kros.Aux/Media.Test")
add_subdirectory("Kros.XrUi.Server")

add_subdirectory("Kros.TestApps/Cli-Context")
add_subdirectory("Kros.TestApps/Cli-TextActivity")

#add_subdirectory("Kros.Shells/XrUi")
add_subdirectory("Kros.Sdk/Simulator")
