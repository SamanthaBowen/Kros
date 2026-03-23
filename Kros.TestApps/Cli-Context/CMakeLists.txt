file(GLOB_RECURSE KrosTestAppsCliContext_Src "${PROJECT_SOURCE_DIR}/Kros.TestApps/Cli-Context/src/*.cpp")
add_executable("Kros.TestApps.Cli-Context" "${KrosTestAppsCliContext_Src}")

target_include_directories("Kros.TestApps.Cli-Context" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.TestApps/Cli-Test/src")
target_include_directories("Kros.TestApps.Cli-Context" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Client/src")
target_include_directories("Kros.TestApps.Cli-Context" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
target_include_directories("Kros.TestApps.Cli-Context" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.TestApps.Cli-Context" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")

target_link_libraries("Kros.TestApps.Cli-Context" "Kros.Core.Client")
