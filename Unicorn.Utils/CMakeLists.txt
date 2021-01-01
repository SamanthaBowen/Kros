cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornUtils_Src "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src/*.cpp")
add_library("Unicorn.Utils" SHARED ${UnicornUtils_Src})

set_target_properties("Unicorn.Utils" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Unicorn.Utils" PRIVATE "${PROJECT_SOURCE_DIR}/external/icu4c/source/common")

target_link_libraries("Unicorn.Utils" "icui18n")
target_link_libraries("Unicorn.Utils" "icuuc")
