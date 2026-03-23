file(GLOB_RECURSE KrosCoreCln_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Client/src/*.cpp")
file(GLOB_RECURSE KrosCoreCom_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src/*.cpp")
add_library("Kros.Core.Client" SHARED "${KrosCoreCln_Src}" "${KrosCoreCom_Src}")

set_target_properties("Kros.Core.Client" PROPERTIES PREFIX "")

target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Client/src")
target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")
target_include_directories("Kros.Core.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/libancillary")

target_link_libraries("Kros.Core.Client" "Kros.Utils")
#target_link_libraries("Kros.Core.Client" "Kros.Core.Common")

target_link_libraries("Kros.Core.Client" "libancillary")
target_link_libraries("Kros.Core.Client" "boost_thread")
