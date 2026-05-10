cmake_minimum_required(VERSION 3.16)
project(file-scanner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(file-scanner
    src/main.cpp
    src/scanner.cpp
    src/file_indexer.cpp
    src/utils.cpp
)

target_include_directories(file-scanner PRIVATE
    src
    include
)
