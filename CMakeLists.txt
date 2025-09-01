cmake_minimum_required(VERSION 3.17)

project(mani-expl)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

add_library(psl
src/psl/iostream.cpp
src/psl/fstream.cpp
src/psl/string.cpp
src/psl/chrono.cpp
src/psl/memory.cpp
src/psl/system.cpp
src/psl/check.cpp
)
target_include_directories(psl PUBLIC src/)
target_compile_options(psl PRIVATE -Wall -Wextra -pedantic)
set_target_properties(psl PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_executable(mani-expl 
src/vecmath.cpp
src/fileio.cpp
src/main.cpp
src/log.cpp
src/glad/glad.c
)
target_include_directories(mani-expl PUBLIC src)

find_package(glfw3 REQUIRED)
target_link_libraries(mani-expl PUBLIC psl glfw)