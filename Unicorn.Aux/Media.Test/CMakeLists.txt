cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornAuxMediaTest_Src "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Media.Test/src/*.cpp")
add_executable("Unicorn.Aux.Media.Test" ${UnicornAuxMediaTest_Src})

target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Graphics/Colors.Client/src")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Media.Client/src")

target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")

target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/build")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/core/include")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/highgui/include")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgcodecs/include")
target_include_directories("Unicorn.Aux.Media.Test" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/videoio/include")

target_link_libraries("Unicorn.Aux.Media.Test" "Unicorn.Aux.Media.Client")
target_link_libraries("Unicorn.Aux.Media.Test" "Unicorn.Utils")
target_link_libraries("Unicorn.Aux.Media.Test" "cblas")
target_link_libraries("Unicorn.Aux.Media.Test" "pthread")
target_link_libraries("Unicorn.Aux.Media.Test" "opencv_core")
target_link_libraries("Unicorn.Aux.Media.Test" "opencv_highgui")
target_link_libraries("Unicorn.Aux.Media.Test" "opencv_imgcodecs")
target_link_libraries("Unicorn.Aux.Media.Test" "opencv_imgproc")
target_link_libraries("Unicorn.Aux.Media.Test" "opencv_videoio")
