cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxGraphicsColorsCln_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Graphics/Colors.Client/src/*.cpp")
add_library("Unicorn.Aux.Graphics.Colors.Client" SHARED ${UnicornAuxGraphicsColorsCln_Src})

set_target_properties("Unicorn.Aux.Graphics.Colors.Client" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Graphics/Colors.Client/src")
target_include_directories("Unicorn.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Unicorn.Aux.Graphics.Colors.Client" "Unicorn.Utils")
target_link_libraries("Unicorn.Aux.Graphics.Colors.Client" "lcms2")
