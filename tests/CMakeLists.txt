cmake_minimum_required(VERSION 3.16)

# Create test executable
set(TEST_SOURCES
    test_codegen.cpp
    ../src/lexer.cpp
    ../src/parser.cpp
    ../src/ast_nodes.cpp
    ../src/symbol_table.cpp
    ../src/instruction.cpp
    ../src/code_generator.cpp
    ../src/virtual_machine.cpp
    ../src/tiny_compiler.cpp
)

add_executable(test-codegen ${TEST_SOURCES})
target_include_directories(test-codegen PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)

# Register tests
add_test(NAME CodeGeneratorTests COMMAND test-codegen)
