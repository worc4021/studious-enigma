cmake_minimum_required(VERSION 3.10)
project(DllMainExample)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(src/second)
add_subdirectory(src/first)
add_subdirectory(src/proxy)
add_subdirectory(src/main)
