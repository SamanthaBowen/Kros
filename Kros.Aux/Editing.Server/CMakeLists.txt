cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxClipSrv_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Clipboards.Server/src/*.cpp")
add_library("Kros.Aux.Clipboards.Server" SHARED ${KrosAuxClipSrv_Src})

set_target_properties("Kros.Aux.Clipboards.Server" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Clipboards.Server/src")
target_include_directories("Kros.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Clipboards.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Kros.Aux.Clipboards.Server" "Kros.Utils")
