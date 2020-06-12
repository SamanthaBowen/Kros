cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE UnicornXrSrv_Src "${PROJECT_SOURCE_DIR}/Unicorn.Xr.Server/src/*.cpp")
add_library("Unicorn.Xr.Server" SHARED ${UnicornXrSrv_Src})

set_target_properties("Unicorn.Xr.Server" PROPERTIES PREFIX "")

find_package(Freetype REQUIRED)
include_directories(${FREETYPE_INCLUDE_DIRS})

target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Xr.Server/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Utils/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Core.Standalone/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Clipboards.Server/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Editing.Server/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Fonts.Client/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Geolocation.Server/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Graphics/Colors.Client/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Input.Client/src")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/Unicorn.Aux/Media.Client/src")

target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/boost")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/FreeImage/Dist")

target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ogre/build/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ogre/OgreMain/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ogre/Components/Bites/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ogre/Components/Overlay/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ogre/RenderSystems/GLSupport/include")

target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/ois/includes")

target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/build")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/core/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgcodecs/include")
target_include_directories("Unicorn.Xr.Server" PRIVATE "${PROJECT_SOURCE_DIR}/external/opencv/modules/imgproc/include")

target_link_libraries("Unicorn.Xr.Server" "Unicorn.Aux.Clipboards.Server")
target_link_libraries("Unicorn.Xr.Server" "Unicorn.Aux.Geolocation.Server")
target_link_libraries("Unicorn.Xr.Server" "Unicorn.Aux.Graphics.Colors.Client")
target_link_libraries("Unicorn.Xr.Server" "Unicorn.Aux.Input.Client")
target_link_libraries("Unicorn.Xr.Server" "Unicorn.Utils")
target_link_libraries("Unicorn.Xr.Server" "freeimageplus")
target_link_libraries("Unicorn.Xr.Server" "OgreMain")
target_link_libraries("Unicorn.Xr.Server" "OgreBites")
target_link_libraries("Unicorn.Xr.Server" "OgreOverlay")
target_link_libraries("Unicorn.Xr.Server" "OIS")
target_link_libraries("Unicorn.Xr.Server" "opencv_core")
