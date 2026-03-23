file(GLOB_RECURSE KrosCoreCom_Src "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src/*.cpp")
#add_library("Kros.Core.Common" STATIC ${KrosCoreCom_Src})

#set_target_properties("Kros.Core.Common" PROPERTIES PREFIX "")

#target_include_directories("Kros.Core.Common" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
#target_include_directories("Kros.Core.Common" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

#target_include_directories("Kros.Core.Common" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
#target_include_directories("Kros.Core.Common" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")

#target_link_libraries("Kros.Core.Common" "Kros.Utils")
