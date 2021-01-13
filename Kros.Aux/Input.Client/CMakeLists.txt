cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxInputCln_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Input.Client/src/*.cpp")
add_library("Unicorn.Aux.Input.Client" SHARED ${UnicornAuxInputCln_Src})

set_target_properties("Unicorn.Aux.Input.Client" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Input.Client/src")
target_include_directories("Unicorn.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")

target_include_directories("Unicorn.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Unicorn.Aux.Input.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/ois/includes")

target_link_libraries("Unicorn.Aux.Input.Client" "Unicorn.Utils")
target_link_libraries("Unicorn.Aux.Input.Client" "OIS")
