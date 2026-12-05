cmake_minimum_required(VERSION 3.16)
project(wta_ga CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(wta_ga src/main.cpp src/problem.cpp src/ga.cpp)
target_include_directories(wta_ga PRIVATE include)
target_compile_options(wta_ga PRIVATE -Wall -Wextra)
