cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosCoreSa_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Standalone/src/*.cpp")
add_library("Kros.Core.Standalone" STATIC ${KrosCoreSa_Src})

set_target_properties("Kros.Core.Standalone" PROPERTIES PREFIX "")

target_include_directories("Kros.Core.Standalone" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Standalone/src")
