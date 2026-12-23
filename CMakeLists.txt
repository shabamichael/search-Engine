
cmake_minimum_required(VERSION 3.28)

project(
    SearchEngine
    VERSION 1.0.0
    DESCRIPTION "A modular C++23 Search Engine"
    LANGUAGES C CXX
)

# C++ configuration
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU"
   OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")

    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )

endif()

# Application
add_executable(search_engine
    src/main.cpp
    src/core/Document.cpp
)

target_include_directories(search_engine
    PRIVATE
        ${PROJECT_SOURCE_DIR}/lib/include/core/
        ${PROJECT_SOURCE_DIR}/lib/include/
)
