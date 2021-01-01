cmake_minimum_required(VERSION 3.10)

get_filename_component(UNICORN_CMAKE_TOOLCHAIN_FILE "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)

ExternalProject_Add(
	"Project_bullet3"
	
	# Download
	GIT_SUBMODULES bullet3
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/bullet3"
	CMAKE_GENERATOR ${CMAKE_GENERATOR}
	CMAKE_ARGS "-DCMAKE_TOOLCHAIN_FILE=${UNICORN_CMAKE_TOOLCHAIN_FILE}"
	CMAKE_ARGS "-DCMAKE_INSTALL_PREFIX=${CMAKE_SOURCE_DIR}/external/bullet3/install"
	CMAKE_CACHE_ARGS "-DBUILD_BULLET2_DEMOS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_CPU_DEMOS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_EXTRAS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_OPENGL3_DEMOS_DEMOS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DBUILD_SHARED_LIBS:BOOL=ON"
	CMAKE_CACHE_ARGS "-DBUILD_UNIT_TESTS:BOOL=OFF"
	CMAKE_CACHE_ARGS "-DINSTALL_LIBS:BOOL=ON"
	CMAKE_CACHE_ARGS "-DUSE_DOUBLE_PRECISION:BOOL=OFF"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/bullet3/build"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Collision/libBullet3Collision.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Common/libBullet3Common.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Dynamics/libBullet3Dynamics.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Geometry/libBullet3Geometry.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3OpenCL/libBullet3OpenCL.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Serialize/libBullet3Serialize.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/BulletCollision/libBulletCollision.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/LinearMath/libLinearMath.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/bullet3/install"
	INSTALL_COMMAND ":"
)

add_library(Bullet3Common SHARED IMPORTED)
add_dependencies(Bullet3Common Project_bullet3)
set_property(TARGET Bullet3Common PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Common/libBullet3Common.so")

add_library(Bullet3Collision SHARED IMPORTED)
add_dependencies(Bullet3Collision Project_bullet3)
set_property(TARGET Bullet3Collision PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/Bullet3Collision/libBullet3Collision.so")

add_library(BulletLinearMath SHARED IMPORTED)
set_property(TARGET BulletLinearMath PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/LinearMath/libLinearMath.so")

add_library(BulletCollision SHARED IMPORTED)
add_dependencies(BulletCollision BulletLinearMath)
set_property(TARGET BulletCollision PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/bullet3/build/src/BulletCollision/libBulletCollision.so")
