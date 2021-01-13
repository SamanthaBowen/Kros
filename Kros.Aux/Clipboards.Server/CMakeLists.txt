cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxEditSrv_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Editing.Server/src/*.cpp")
add_library("Kros.Aux.Editing.Server" SHARED ${KrosAuxEditSrv_Src})

set_target_properties("Kros.Aux.Editing.Server" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Editing.Server/src")
target_include_directories("Kros.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Kros.Aux.Editing.Server" "Kros.Utils")
