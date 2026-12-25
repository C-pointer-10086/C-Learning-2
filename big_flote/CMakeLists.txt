cmake_minimum_required(VERSION 3.10)
project(big_flote C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

add_executable(bignum
    src/input.c
    src/memory_management.c
    src/main.c
)

target_include_directories(bignum PRIVATE include/)
