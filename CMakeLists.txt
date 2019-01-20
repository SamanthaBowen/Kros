cmake_minimum_required(VERSION 3.12)

set(CMAKE_TOOLCHAIN_FILE "build/utils/unicorn.toolchain.cmake")
include("build/utils/unicorn.toolchain.cmake")

include("${CMAKE_ROOT}/Modules/ExternalProject.cmake")

project("Unicorn" CXX)

include("external/boost.cmake")
include("external/freeimage.cmake")
include("external/glslang.cmake")
include("external/icu4c.cmake")
include("external/ogre.cmake")
include("external/ois.cmake")
include("external/opencv.cmake")
include("external/openvr.cmake")

add_compile_options(-std=c++17)

add_subdirectory("Unicorn.Utils")
add_subdirectory("Unicorn.Aux/Clipboards.Server")
add_subdirectory("Unicorn.Aux/Editing.Server")
add_subdirectory("Unicorn.Aux/Geolocation.Server")
add_subdirectory("Unicorn.Aux/Graphics/Colors.Client")
add_subdirectory("Unicorn.Xr.Server")
add_subdirectory("Unicorn.Sdk/Simulator")
