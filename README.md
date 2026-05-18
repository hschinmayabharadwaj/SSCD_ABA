# TINY Language Code Generator (Lex/Yacc Implementation)

A complete compiler implementation for the TINY language using industry-standard **Lex** and **Yacc** tools, featuring a full compilation pipeline from declarative lexical specifications through code generation to virtual machine execution.

## Overview

This project implements Kenneth Louden's TINY language compiler using C++17, providing:

- **Lexical Analysis (Lex)**: Declarative token specifications with keyword recognition and comment handling
- **Syntax Analysis (Yacc)**: Grammar-based parser with automatic AST construction
- **Code Generation**: Stack machine instruction generation with control flow support
- **Virtual Machine**: Execution engine for stack-based operations
- **Symbol Table**: Implicit variable declaration tracking

**For detailed information about Lex and Yacc, see [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md).**

## Building

### Prerequisites
- C++17 compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16 or higher
- **Flex** (Lex implementation)
- **Bison** (Yacc implementation)
- macOS, Linux, or Windows

**Quick Install:**
```bash
# macOS
brew install flex bison

# Linux (Ubuntu/Debian)
sudo apt-get install flex bison

# Linux (Fedora/RHEL)
sudo dnf install flex bison

# Windows (MSYS2)
pacman -S flex bison
```

### Build Instructions

```bash
cd tiny-codegen-cpp
mkdir build
cd build
cmake ..
make
make test
```

**See [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) for platform-specific details.**

### Running the Compiler

```bash
./tiny-compiler examples/factorial.tiny -i 5

# Options:
#   -c, --code       Display generated code
#   -r, --report     Show full compilation report
#   -i <inputs>      Provide comma-separated inputs
```

## Quick Examples

### Simple Arithmetic
```tiny
x := 10 + 5;
y := x * 2;
write y;
```

### Factorial (with input)
```tiny
read n;
result := 1;
while n > 1 do
    result := result * n;
    n := n - 1;
end;
write result;
```

### Conditional Logic
```tiny
read x;
if x > 10 then
    write 1;
else
    write 0;
end;
```

## Architecture

### Core Components

1. **Lexer** (`lexer.h/cpp`): Tokenizes TINY source code
2. **Parser** (`parser.h/cpp`): Builds AST from tokens
3. **AST Nodes** (`ast_nodes.h/cpp`): Abstract syntax tree representation
4. **Code Generator** (`code_generator.h/cpp`): Generates stack machine instructions
5. **Virtual Machine** (`virtual_machine.h/cpp`): Executes instructions
6. **Symbol Table** (`symbol_table.h/cpp`): Variable declaration tracking
7. **TinyCompiler** (`tiny_compiler.h/cpp`): Pipeline orchestrator

### Type System

All TINY variables are **integers**. Variable declaration is implicit on first use.

### Instruction Set

21 opcodes for stack-based execution:
- Data: LOAD_CONST, LOAD_VAR, STORE_VAR
- Arithmetic: ADD, SUB, MUL, DIV, MOD
- Comparison: EQ, LT, GT, LE, GE, NE
- Logic: NOT, AND, OR
- Control: JMP, JMP_FALSE, JMP_TRUE
- I/O: READ, WRITE
- Halt: HALT

## File Structure

```
tiny-codegen-cpp/
├── include/          # Header files
│   ├── common.h
│   ├── token.h
│   ├── lexer.h
│   ├── parser.h
│   ├── ast_nodes.h
│   ├── symbol_table.h
│   ├── instruction.h
│   ├── code_generator.h
│   ├── virtual_machine.h
│   └── tiny_compiler.h
├── src/              # Implementation files
│   ├── main.cpp
│   ├── lexer.cpp
│   ├── parser.cpp
│   ├── ast_nodes.cpp
│   ├── symbol_table.cpp
│   ├── instruction.cpp
│   ├── code_generator.cpp
│   ├── virtual_machine.cpp
│   └── tiny_compiler.cpp
├── tests/            # Test suite
│   ├── CMakeLists.txt
│   └── test_codegen.cpp
├── examples/         # Example TINY programs
│   ├── simple.tiny
│   ├── factorial.tiny
│   ├── fibonacci.tiny
│   └── even_odd.tiny
└── CMakeLists.txt    # Build configuration
```

## Testing

Run the comprehensive test suite:

```bash
cd build
make test
```

Tests validate:
- Simple assignments
- Arithmetic operations
- Read/write I/O
- If-then-else conditionals
- While loops
- Complex algorithms (factorial, fibonacci)
- Comparison operators
- Multiple I/O operations

## Language Reference

### Keywords
- `read`, `write` — I/O operations
- `if`, `then`, `else`, `end` — Conditionals
- `while`, `do`, `end` — Loops

### Operators
- Arithmetic: `+`, `-`, `*`, `/`, `%`
- Comparison: `=`, `<`, `>`, `<=`, `>=`, `!=`
- Assignment: `:=`

### Grammar

```
program → statement_list
statement_list → statement { statement }
statement → assignment | read | write | if | while
assignment → ID := expression ;
read → read ID ;
write → write expression ;
if → if expression then statement_list [ else statement_list ] end ;
while → while expression do statement_list end ;
expression → simple_expression [ relop simple_expression ]
simple_expression → term { addop term }
term → factor { mulop factor }
factor → ( expression ) | NUMBER | ID | - factor
```

## Design Patterns

- **Visitor Pattern**: For AST traversal across compilation phases
- **Recursive Descent Parsing**: With left-recursion elimination
- **Label Patching**: For efficient forward jump resolution
- **Implicit Declaration**: Following TINY language semantics

## Performance

- Fast single-pass lexing and parsing
- Efficient stack-based code execution
- Low memory footprint with smart pointer management

## Compatibility

- **C++ Standard**: C++17 or higher
- **Operating Systems**: macOS, Linux, Windows
- **Build System**: CMake 3.16+

## Notes

- All arithmetic uses 32-bit signed integers
- Division performs integer division (floor division)
- Variables are implicitly declared on first use
- Comments use `{ }` syntax (nested comments not supported)

## License

Educational implementation based on Kenneth Louden's "Compiler Construction" textbook.
