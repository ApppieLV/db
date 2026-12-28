cmake_minimum_required(VERSION 3.25)
project(DB CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(DB
        src/main.cpp
        src/storage.cpp
        src/table.cpp
)

target_include_directories(DB PRIVATE src)

target_compile_options(DB PRIVATE -Wall -Wextra)
