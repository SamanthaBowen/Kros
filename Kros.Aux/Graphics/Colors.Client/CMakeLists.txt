cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxGraphicsColorsCln_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Graphics/Colors.Client/src/*.cpp")
add_library("Kros.Aux.Graphics.Colors.Client" SHARED ${KrosAuxGraphicsColorsCln_Src})

set_target_properties("Kros.Aux.Graphics.Colors.Client" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Graphics/Colors.Client/src")
target_include_directories("Kros.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Graphics.Colors.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Kros.Aux.Graphics.Colors.Client" "Kros.Utils")
target_link_libraries("Kros.Aux.Graphics.Colors.Client" "lcms2")
