cmake_minimum_required(VERSION 3.10)
project(HashMap)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

add_executable(hashmap
    src/main.c
    src/hashmap.c
    src/utils/hash.c
)
