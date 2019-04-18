cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornCoreSa_Src "${PROJECT_SOURCE_DIR}/Unicorn.Core.Standalone/src/*.cpp")
add_library("Unicorn.Core.Standalone" STATIC ${UnicornCoreSa_Src})

set_target_properties("Unicorn.Core.Standalone" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Core.Standalone" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Core.Standalone/src")
