
cmake_minimum_required(VERSION 3.28)

project(
    SearchEngine
    VERSION 1.0.0.0
    DESCRIPTION "A modular C++23 Search Engine"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()

add_subdirectory(modules)
