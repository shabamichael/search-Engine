# 1. Specify the minimum CMake version
cmake_minimum_required(VERSION 3.28)


# 2. Define the project name and language
project(
    SearchEngine
    VERSION 1.0.0.0
    DESCRIPTION "A modular C++23 Search Engine"
    LANGUAGES C CXX
)

# 3. Set the C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


enable_testing()

add_subdirectory(modules)
