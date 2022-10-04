cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosUtils_Src "${PROJECT_SOURCE_DIR}/Kros.Utils/src/*.cpp")
add_library("Kros.Utils" SHARED ${KrosUtils_Src})

set_target_properties("Kros.Utils" PROPERTIES PREFIX "")

target_include_directories("Kros.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Kros.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/external/icu4c/source/common")
target_include_directories("Kros.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/external/uriparser/install/include")

target_link_libraries("Kros.Utils" "icui18n")
target_link_libraries("Kros.Utils" "icuuc")
target_link_libraries("Kros.Utils" "uriparser")
