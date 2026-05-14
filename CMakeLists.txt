cmake_minimum_required(VERSION 3.16)
project(tiny-codegen-cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR})

# Source files
set(SOURCES
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/ast_nodes.cpp
    src/symbol_table.cpp
    src/instruction.cpp
    src/code_generator.cpp
    src/virtual_machine.cpp
    src/tiny_compiler.cpp
)

# Create executable
add_executable(tiny-compiler ${SOURCES})

# Enable testing
enable_testing()

# Add test directory
add_subdirectory(tests)
