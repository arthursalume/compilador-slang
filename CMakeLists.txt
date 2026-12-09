cmake_minimum_required(VERSION 3.20)
project(compiler C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(compiler_lib
    src/compiler/token.c
    src/compiler/lexer.c
    src/compiler/ast.c
    src/compiler/parser.c
)


target_include_directories(compiler_lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(compiler_lib PRIVATE
    -Wall -Wextra -Wpedantic
)

add_executable(compiler
    src/main.c
)

target_link_libraries(compiler PRIVATE compiler_lib)

