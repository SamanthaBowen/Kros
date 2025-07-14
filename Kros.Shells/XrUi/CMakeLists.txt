file(GLOB_RECURSE KrosShellsXrUi_Src "${PROJECT_SOURCE_DIR}/Kros.Shells/XrUi/src/*.cpp")
add_library("Kros.Shells.XrUi" SHARED ${KrosShellsXrUi_Src})


target_include_directories("Kros.Shells.XrUi" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Shells/XrUi/src")
target_include_directories("Kros.Shells.XrUi" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.XrUi.Server/src")
target_include_directories("Kros.Shells.XrUi" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_link_libraries("Kros.Shells.XrUi" "Kros.XrUi.Server")
target_link_libraries("Kros.Shells.XrUi" "Kros.Utils")
