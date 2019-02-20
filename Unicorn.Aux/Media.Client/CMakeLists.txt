cmake_minimum_required(VERSION 3.12)

file(GLOB_RECURSE UnicornAuxMediaCln_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Media.Client/src/*.cpp")
add_library("Unicorn.Aux.Media.Client" SHARED ${UnicornAuxMediaCln_Src})

set_target_properties("Unicorn.Aux.Media.Client" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Media.Client/src")
target_include_directories("Unicorn.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Graphics/Colors.Client/src")

target_link_libraries("Unicorn.Aux.Media.Client" "v4l2")
target_link_libraries("Unicorn.Aux.Media.Client" "Unicorn.Utils")
target_link_libraries("Unicorn.Aux.Media.Client" "Unicorn.Aux.Graphics.Colors.Client")
