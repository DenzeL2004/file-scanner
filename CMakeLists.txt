cmake_minimum_required(VERSION 3.16)
project(file-scanner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(file-scanner-core STATIC
    src/scanner.cpp
    src/file_indexer.cpp
    src/utils.cpp
    src/http_server.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(file-scanner-core PUBLIC Threads::Threads)

target_include_directories(file-scanner-core PUBLIC
    src
    include
)

add_executable(file-scanner src/main.cpp)
target_link_libraries(file-scanner PRIVATE file-scanner-core)

option(BUILD_TESTS ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()
