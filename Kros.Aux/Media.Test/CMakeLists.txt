cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE KrosAuxMediaTest_Src "${PROJECT_SOURCE_DIR}/Kros.Aux/Media.Test/src/*.cpp")
add_executable("Kros.Aux.Media.Test" ${KrosAuxMediaTest_Src})

target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Utils/src")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Graphics/Colors.Client/src")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Kros.Aux/Media.Client/src")

target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/build")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/core/include")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/highgui/include")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgcodecs/include")
target_include_directories("Kros.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/videoio/include")

target_link_libraries("Kros.Aux.Media.Test" "Kros.Aux.Media.Client")
target_link_libraries("Kros.Aux.Media.Test" "Kros.Utils")
target_link_libraries("Kros.Aux.Media.Test" "cblas")
target_link_libraries("Kros.Aux.Media.Test" "pthread")
target_link_libraries("Kros.Aux.Media.Test" "opencv_core")
target_link_libraries("Kros.Aux.Media.Test" "opencv_highgui")
target_link_libraries("Kros.Aux.Media.Test" "opencv_imgcodecs")
target_link_libraries("Kros.Aux.Media.Test" "opencv_imgproc")
target_link_libraries("Kros.Aux.Media.Test" "opencv_videoio")
