# Kros Native SDK CMake Toolchain File

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Clang triple reflects kernel used.
#set(KROS_TRIPLE x86_64-unknown-linux-gnu)

set_property(GLOBAL PROPERTY TARGET_SUPPORTS_SHARED_LIBS ON)

# It's important to use a consistent language version since headers may use preprocessor to change the API.
set(CMAKE_CXX_STANDARD 17)

# Use Clang.
set(CMAKE_C_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET ${triple})
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_CXX_COMPILER_TARGET ${triple})

# Use libc++, not libstdc++.
#add_compile_options(-stdlib=libc++)
#add_link_options(-stdlib=libc++)
#link_libraries(c++ c++abi)

# Use libstdc++
add_compile_options(-stdlib=libstdc++)
add_link_options(-stdlib=libstdc++)
link_libraries(stdc++)
