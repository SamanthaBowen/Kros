file(GLOB_RECURSE KrosTestAppsCliTextActivity_Src "${PROJECT_SOURCE_DIR}/Kros.TestApps/Cli-TextActivity/src/*.cpp")
add_executable("Kros.TestApps.Cli-TextActivity" "${KrosTestAppsCliTextActivity_Src}")

target_include_directories("Kros.TestApps.Cli-TextActivity" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.TestApps/Cli-TextActivity/src")
target_include_directories("Kros.TestApps.Cli-TextActivity" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Client/src")
target_include_directories("Kros.TestApps.Cli-TextActivity" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
target_include_directories("Kros.TestApps.Cli-TextActivity" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.TestApps.Cli-TextActivity" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")

target_link_libraries("Kros.TestApps.Cli-TextActivity" "Kros.Core.Client")
