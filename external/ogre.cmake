cmake_minimum_required(VERSION 3.10)

get_filename_component(KROS_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_ogre"
	
	DEPENDS Project_FreeImage
	
	# Download
	GIT_SUBMODULES ogre
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/ogre"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${KROS_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/ogre/install"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_COMPONENT_CSHARP:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_COMPONENT_PYTHON:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_COMPONENT_OVERLAY_IMGUI:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_PLUGIN_CG:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_PLUGIN_GLSLANG:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_RENDERSYSTEM_D3D9:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_RENDERSYSTEM_D3D11:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_RENDERSYSTEM_GL:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_RENDERSYSTEM_GLES2:BOOL=ON"
	CMAKE_CACHE_ARGS "-DOGRE_BUILD_RENDERSYSTEM_METAL:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DOGRE_CONFIG_DOUBLE:BOOL=ON"
	CMAKE_CACHE_ARGS "-DOGRE_ENABLE_PRECOMPILED_HEADERS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DFreeImage_INCLUDE_DIR:PATH=${PROJECT_SOURCE_DIR}/external/FreeImage/Dist"
	CMAKE_CACHE_ARGS "-DFreeImage_LIBRARY_DBG:FILEPATH=${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimage.a"
	CMAKE_CACHE_ARGS "-DFreeImage_LIBRARY_REL:FILEPATH=${PROJECT_SOURCE_DIR}/external/FreeImage/Dist/libfreeimage.a"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/ogre/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreMain.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreBites.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreOverlay.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/RenderSystem_GL3Plus.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/ogre/inst"
	INSTALL_COMMAND ":"
)

add_library(OgreMain SHARED IMPORTED)
add_dependencies(OgreMain Project_ogre)
set_property(TARGET OgreMain PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreMain.so")

add_library(OgreBites SHARED IMPORTED)
add_dependencies(OgreBites Project_ogre)
set_property(TARGET OgreBites PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreBites.so")

add_library(OgreOverlay SHARED IMPORTED)
add_dependencies(OgreOverlay Project_ogre)
set_property(TARGET OgreOverlay PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/libOgreOverlay.so")

add_library(OgreRenderSystem_GL3Plus SHARED IMPORTED)
add_dependencies(OgreRenderSystem_GL3Plus Project_ogre)
set_property(TARGET OgreRenderSystem_GL3Plus PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/ogre/build/lib/RenderSystem_GL3Plus.so")
