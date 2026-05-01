cmake_minimum_required(VERSION 4.2)
project(csv_project)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(lib)

add_executable(csv_project main.cpp)

target_link_libraries(csv_project PRIVATE csv_lib)