cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxGeoSrv_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Geolocation.Server/src/*.cpp")
add_library("Kros.Aux.Geolocation.Server" SHARED ${KrosAuxGeoSrv_Src})

set_target_properties("Kros.Aux.Geolocation.Server" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Geolocation.Server/src")
target_include_directories("Kros.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Geolocation.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Kros.Aux.Geolocation.Server" "Kros.Utils")
