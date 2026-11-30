cmake_minimum_required(VERSION 3.20)

project(cppmicrograd LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Matplot++ CONFIG REQUIRED)

add_executable(cppmicrograd src/main.cpp)

target_include_directories(cppmicrograd PRIVATE include)

target_link_libraries(cppmicrograd PRIVATE Matplot++::matplot)