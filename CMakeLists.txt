cmake_minimum_required(VERSION 3.10)

set(CMAKE_TOOLCHAIN_FILE "build/utils/unicorn.toolchain.cmake")
include("build/utils/unicorn.toolchain.cmake")

include("${CMAKE_ROOT}/Modules/ExternalProject.cmake")

project("Unicorn" CXX)

option(UNICORN_WITH_OPENVR "Enable Valve's OpenVR/SteamVR API" ON)

include("external/boost.cmake")
include("external/bullet3.cmake")
include("external/freeimage.cmake")
include("external/glslang.cmake")
include("external/icu4c.cmake")
include("external/ogre.cmake")
include("external/ois.cmake")
include("external/opencv.cmake")

# OpenVR Support
if(UNICORN_WITH_OPENVR)
	include("external/openvr.cmake")
	
	add_compile_definitions(UNICORN_WITH_OPENVR=1)
endif()

add_compile_options(-std=c++17)
add_compile_options(-Wno-inconsistent-missing-override)

# Debug Options
if (CMAKE_BUILD_TYPE EQUAL "Debug")
    add_compile_options(-fsanitize=address)
    add_compile_options(-fno-omit-frame-pointer)
endif (CMAKE_BUILD_TYPE EQUAL "Debug")

add_subdirectory("Unicorn.Utils")
add_subdirectory("Unicorn.Aux/Clipboards.Server")
add_subdirectory("Unicorn.Aux/Editing.Server")
add_subdirectory("Unicorn.Aux/Geolocation.Server")
add_subdirectory("Unicorn.Aux/Graphics/Colors.Client")
add_subdirectory("Unicorn.Aux/Input.Client")
add_subdirectory("Unicorn.Aux/Media.Client")
add_subdirectory("Unicorn.Aux/Media.Test")
add_subdirectory("Unicorn.Xr.Server")
add_subdirectory("Unicorn.Sdk/Simulator")
