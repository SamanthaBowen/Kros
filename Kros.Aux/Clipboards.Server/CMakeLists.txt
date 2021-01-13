cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxEditSrv_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Editing.Server/src/*.cpp")
add_library("Unicorn.Aux.Editing.Server" SHARED ${UnicornAuxEditSrv_Src})

set_target_properties("Unicorn.Aux.Editing.Server" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Editing.Server/src")
target_include_directories("Unicorn.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Editing.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Unicorn.Aux.Editing.Server" "Unicorn.Utils")
