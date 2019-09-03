cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxClipSrv_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Clipboards.Server/src/*.cpp")
add_library("Unicorn.Aux.Clipboards.Server" SHARED ${UnicornAuxClipSrv_Src})

set_target_properties("Unicorn.Aux.Clipboards.Server" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Clipboards.Server/src")
target_include_directories("Unicorn.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Unicorn.Aux.Clipboards.Server" "Unicorn.Utils")
