file(GLOB_RECURSE KrosAuxMediaCln_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Media.Client/src/*.cpp")
add_library("Kros.Aux.Media.Client" SHARED ${KrosAuxMediaCln_Src})

set_target_properties("Kros.Aux.Media.Client" PROPERTIES PREFIX "")

target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Media.Client/src")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Graphics/Colors.Client/src")

target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/Cupl-Cpp/include")

target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/build")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/core/include")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/calib3d/include")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/features2d/include")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/flann/include")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgcodecs/include")
target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgproc/include")

target_include_directories("Kros.Aux.Media.Client" PRIVATE "${PROJECT_SOURCE_DIR}/external/inih")

target_link_libraries("Kros.Aux.Media.Client" "v4l2")
target_link_libraries("Kros.Aux.Media.Client" "Kros.Utils")
target_link_libraries("Kros.Aux.Media.Client" "Kros.Aux.Graphics.Colors.Client")
target_link_libraries("Kros.Aux.Media.Client" "opencv_core")
target_link_libraries("Kros.Aux.Media.Client" "opencv_calib3d")
target_link_libraries("Kros.Aux.Media.Client" "opencv_imgcodecs")
target_link_libraries("Kros.Aux.Media.Client" "opencv_imgproc")
