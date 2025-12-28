cmake_minimum_required(VERSION 3.5)

project(hack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8 /MP /bigobj /D1033)
    add_definitions(-DNOMINMAX -D_CRT_SECURE_NO_WARNINGS)
endif()

file(GLOB_RECURSE SOURCE
    *.h *.cpp
)
add_library(hack STATIC
    ${SOURCE}
)
