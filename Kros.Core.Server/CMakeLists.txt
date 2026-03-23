file(GLOB_RECURSE KrosCoreSrv_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Server/src/*.cpp")
file(GLOB_RECURSE KrosCoreCom_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src/*.cpp")
add_executable("Kros.Core.Server" ${KrosCoreSrv_Src} ${KrosCoreCom_Src})

set_target_properties("Kros.Core.Server" PROPERTIES PREFIX "")

target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Server/src")
target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")
target_include_directories("Kros.Core.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/libancillary")

target_link_libraries("Kros.Core.Server" "Kros.Utils")
#target_link_libraries("Kros.Core.Server" "Kros.Core.Common")

target_link_libraries("Kros.Core.Server" "libancillary")
