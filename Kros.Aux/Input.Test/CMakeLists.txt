file(GLOB_RECURSE KrosAuxInputTest_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Input.Test/src/*.cpp")
add_library("Kros.Aux.Input.Test" SHARED ${KrosAuxInputTest_Src})

set_target_properties("Kros.Aux.Input.Test" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Input.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Input.Test/src")
target_include_directories("Kros.Aux.Input.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Input.Client/src")
target_include_directories("Kros.Aux.Input.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Core.Common/src")
target_include_directories("Kros.Aux.Input.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")

target_include_directories("Kros.Aux.Input.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_link_libraries("Kros.Aux.Input.Test" "Kros.Utils")
target_link_libraries("Kros.Aux.Input.Test" "Kros.Aux.Input.Client")
