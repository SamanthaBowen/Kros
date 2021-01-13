cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxInputCln_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Input.Client/src/*.cpp")
add_library("Kros.Aux.Input.Client" SHARED ${KrosAuxInputCln_Src})

set_target_properties("Kros.Aux.Input.Client" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Input.Client/src")
target_include_directories("Kros.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Kros.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/ois/includes")

target_link_libraries("Kros.Aux.Input.Client" "Kros.Utils")
target_link_libraries("Kros.Aux.Input.Client" "OIS")
