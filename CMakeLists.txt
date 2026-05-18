cmake_minimum_required(VERSION 3.16)
project(tiny-codegen-cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Lex and Yacc
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# Generate lexer and parser from Lex and Yacc files
FLEX_TARGET(Lexer ${CMAKE_SOURCE_DIR}/lexer.l ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp)
BISON_TARGET(Parser ${CMAKE_SOURCE_DIR}/parser.y ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp)
ADD_FLEX_BISON_DEPENDENCY(Lexer Parser)

# Source files
set(SOURCES
    src/main.cpp
    src/ast_nodes.cpp
    src/symbol_table.cpp
    src/instruction.cpp
    src/code_generator.cpp
    src/virtual_machine.cpp
    ${FLEX_Lexer_OUTPUTS}
    ${BISON_Parser_OUTPUTS}
)

# Create executable
add_executable(tiny-compiler ${SOURCES})

# Enable testing
enable_testing()

# Add test directory
add_subdirectory(tests)
