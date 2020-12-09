cmake_minimum_required(VERSION 3.10)

ExternalProject_Add(
	"Project_boost"
	
	# Download
	GIT_SUBMODULES boost
	
	# Configure
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/boost"
	CONFIGURE_COMMAND "./bootstrap.sh"
	
	# Build
	BINARY_DIR "${CMAKE_SOURCE_DIR}/external/boost"
	BUILD_COMMAND "./b2" toolset=clang cxxflags="-stdlib=libstdc++" linkflags="-stdlib=libstdc++" --with-atomic --with-chrono --with-iostreams --with-program_options --with-locale --with-system --with-thread
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_atomic.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_chrono.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_iostreams.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_program_options.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_locale.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_system.so"
	BUILD_BYPRODUCTS "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_thread.so"
	
	# Install (or rather, don't install)
	INSTALL_DIR "${CMAKE_SOURCE_DIR}/external/boost"
	INSTALL_COMMAND ":"
)

add_library(boost_atomic SHARED IMPORTED)
set_target_properties(boost_atomic PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_atomic.so")
add_dependencies(boost_atomic Project_boost)

add_library(boost_chrono SHARED IMPORTED)
set_target_properties(boost_chrono PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_chrono.so")
add_dependencies(boost_chrono Project_boost)

add_library(boost_iostreams SHARED IMPORTED)
set_target_properties(boost_iostreams PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_iostreams.so")
add_dependencies(boost_iostreams Project_boost)

add_library(boost_program_options SHARED IMPORTED)
set_target_properties(boost_program_options PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_program_options.so")
add_dependencies(boost_program_options Project_boost)

add_library(boost_locale SHARED IMPORTED)
set_target_properties(boost_locale PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_locale.so")
add_dependencies(boost_locale Project_boost)

add_library(boost_system SHARED IMPORTED)
set_target_properties(boost_system PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_system.so")
add_dependencies(boost_system Project_boost)

add_library(boost_thread SHARED IMPORTED)
set_target_properties(boost_thread PROPERTIES IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/external/boost/stage/lib/libboost_thread.so")
add_dependencies(boost_thread Project_boost)
