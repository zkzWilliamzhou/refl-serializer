cmake_minimum_required(VERSION 3.20)
project(refl-serializer VERSION 2.0.0 LANGUAGES CXX)

# C++26 with reflection support
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags for C++26 reflection
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-std=c++2c)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_compile_options(-std=c++2c)
endif()

# Header-only library
add_library(refl-serializer INTERFACE)
target_include_directories(refl-serializer INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Test executable
add_executable(test_serialization tests/test_serialization.cpp)
target_link_libraries(test_serialization PRIVATE refl-serializer)

# Enable testing
enable_testing()
add_test(NAME SerializationTests COMMAND test_serialization)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Installation
install(TARGETS refl-serializer
    EXPORT refl-serializer-targets
    INCLUDES DESTINATION include
)

install(DIRECTORY include/
    DESTINATION include
)