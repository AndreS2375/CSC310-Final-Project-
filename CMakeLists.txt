cmake_minimum_required(VERSION 3.16)

project(HashVsTree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hash_vs_tree
    src/main.cpp
    src/HashTable.cpp
    src/BSTMap.cpp
    src/Benchmark.cpp
)

target_include_directories(hash_vs_tree PRIVATE include)

if (MSVC)
    target_compile_options(hash_vs_tree PRIVATE /W4)
else()
    target_compile_options(hash_vs_tree PRIVATE -Wall -Wextra -Wpedantic)
endif()
