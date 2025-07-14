cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_opencv"
	
	# Download
	GIT_SUBMODULES opencv
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/opencv"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${KROS_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/opencv/install"
	CMAKE_ARGS "-DCMAKE_EXE_LINKER_FLAGS=-lcblas"
	CMAKE_CACHE_ARGS "-DOPENCV_EXTRA_MODULES_PATH:PATH=${CMAKE_SOURCE_DIR}/external/opencv_contrib/modules"
	CMAKE_CACHE_ARGS "-DBUILD_EXAMPLES:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_C_EXAMPLES:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_opencv_gapi:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_opencv_optflow:BOOL=ON"
	CMAKE_CACHE_ARGS "-DWITH_IPP:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DWITH_OPENCL:BOOL=ON"
	CMAKE_CACHE_ARGS "-DWITH_OPENGL:BOOL=ON"
	CMAKE_CACHE_ARGS "-DWITH_VULKAN:BOOL=ON"
	CMAKE_CACHE_ARGS "-DWITH_QT:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DWITH_LAPACK:BOOL=OFF"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/opencv/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_core.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_calib3d.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_dnn.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_features2d.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_flann.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_highgui.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_imgcodecs.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_imgproc.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_objdetect.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_video.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_videoio.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/opencv/install"
	INSTALL_COMMAND ":"
)

add_library(opencv_core SHARED IMPORTED)
add_dependencies(opencv_core Project_opencv)
set_property(TARGET opencv_core PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_core.so")

add_library(opencv_calib3d SHARED IMPORTED)
add_dependencies(opencv_calib3d Project_opencv)
set_property(TARGET opencv_calib3d PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_calib3d.so")

add_library(opencv_dnn SHARED IMPORTED)
add_dependencies(opencv_dnn Project_opencv)
set_property(TARGET opencv_dnn PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_dnn.so")

add_library(opencv_features2d SHARED IMPORTED)
add_dependencies(opencv_features2d Project_opencv)
set_property(TARGET opencv_features2d PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_features2d.so")

add_library(opencv_flann SHARED IMPORTED)
add_dependencies(opencv_flann Project_opencv)
set_property(TARGET opencv_flann PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_flann.so")

add_library(opencv_highgui SHARED IMPORTED)
add_dependencies(opencv_highgui Project_opencv)
set_property(TARGET opencv_highgui PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_highgui.so")

add_library(opencv_imgcodecs SHARED IMPORTED)
add_dependencies(opencv_imgcodecs Project_opencv)
set_property(TARGET opencv_imgcodecs PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_imgcodecs.so")

add_library(opencv_imgproc SHARED IMPORTED)
add_dependencies(opencv_imgproc Project_opencv)
set_property(TARGET opencv_imgproc PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_imgproc.so")

add_library(opencv_objdetect SHARED IMPORTED)
add_dependencies(opencv_objdetect Project_opencv)
set_property(TARGET opencv_objdetect PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_objdetect.so")

add_library(opencv_video SHARED IMPORTED)
add_dependencies(opencv_video Project_opencv)
set_property(TARGET opencv_video PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_video.so")

add_library(opencv_videoio SHARED IMPORTED)
add_dependencies(opencv_videoio Project_opencv)
set_property(TARGET opencv_videoio PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/opencv/build/lib/libopencv_videoio.so")
