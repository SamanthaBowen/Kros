cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxGeoSrv_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Geolocation.Server/src/*.cpp")
add_library("Unicorn.Aux.Geolocation.Server" SHARED ${UnicornAuxGeoSrv_Src})

set_target_properties("Unicorn.Aux.Geolocation.Server" PROPERTIES PREFIX "")

target_include_directories("Unicorn.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Geolocation.Server/src")
target_include_directories("Unicorn.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Unicorn.Aux.Geolocation.Server" "Unicorn.Utils")
