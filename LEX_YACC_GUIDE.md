# TINY Language Code Generator - Lex/Yacc Implementation

## Overview

This project implements a code generator for the TINY language using **Lex** (lexical analyzer generator) and **Yacc** (parser generator). This is a classic compiler construction approach that separates lexical analysis and syntax analysis into declarative specifications.

## What are Lex and Yacc?

### Lex (Flex)
- **Lexical Analyzer Generator**: Converts regular expressions into a lexical analyzer
- Reads pattern specifications from a `.l` file
- Generates `lex.yy.c` (or similar) containing the tokenizer
- Handles:
  - Keyword recognition
  - Token classification
  - Whitespace/comment handling
  - Error reporting

### Yacc (Bison)
- **Parser Generator**: Converts grammar rules into a parser
- Reads grammar specifications from a `.y` file  
- Generates `y.tab.c` (or similar) containing the parser
- Handles:
  - Grammar rule matching
  - AST construction
  - Conflict resolution via precedence rules
  - Error recovery

## Project Structure

```
tiny-codegen-cpp/
├── lexer.l                 # Lex specification for TINY language
├── parser.y               # Yacc specification for TINY grammar
├── include/
│   ├── ast_nodes.h        # AST node definitions
│   ├── code_generator.h   # Code generation phase
│   ├── virtual_machine.h  # VM for executing generated code
│   └── ...
├── src/
│   ├── main.cpp           # Main driver (calls generated parser)
│   ├── ast_nodes.cpp      # AST implementation
│   ├── code_generator.cpp # Code generator implementation
│   ├── virtual_machine.cpp # VM implementation
│   └── ...
└── CMakeLists.txt         # Build configuration with Lex/Yacc support
```

## Compilation Pipeline

### 1. Lexer Generation (lexer.l)
```
lexer.l → Flex → lexer.cpp (generated)
```

The Lex file defines:
- **Keywords**: `read`, `write`, `if`, `then`, `else`, `end`, `while`, `do`
- **Operators**: `:=`, `=`, `<`, `>`, `<=`, `>=`, `!=`, `+`, `-`, `*`, `/`, `%`
- **Delimiters**: `(`, `)`, `;`
- **Comments**: `{ ... }` style comments (skipped)
- **Tokens**: Numbers and identifiers

### 2. Parser Generation (parser.y)
```
parser.y → Bison → parser.cpp, parser.hpp (generated)
```

The Yacc file defines:
- **Grammar rules** for each TINY language construct
- **Token declarations** matching Lex tokens
- **Semantic actions** that build the AST
- **Precedence rules** for operator handling

### 3. Compilation
```
lexer.cpp + parser.cpp + ast_nodes.cpp + ... → Linker → tiny-compiler (executable)
```

## TINY Language Grammar (Lex/Yacc)

### Lex Patterns (lexer.l)

```lex
ID       [a-zA-Z]+           # Identifiers
NUMBER   [0-9]+              # Numbers
:=       Assignment operator
=, <, >, <=, >=, !=   Comparison operators
+, -, *, /, %          Arithmetic operators
```

### Yacc Grammar Rules (parser.y)

```yacc
program         → statement_list
statement_list  → statement | statement_list statement
statement       → assignment_stmt | read_stmt | write_stmt 
                | if_stmt | while_stmt
assignment_stmt → ID := expression ;
read_stmt       → read ID ;
write_stmt      → write expression ;
if_stmt         → if expression then statement_list [else statement_list] end ;
while_stmt      → while expression do statement_list end ;
expression      → simple_expression [relop simple_expression]
simple_expression → term {addop term}
term            → factor {mulop factor}
factor          → NUMBER | ID | (expression) | -factor
```

## Key Files and Their Roles

### lexer.l
- Defines token patterns using regular expressions
- Maps patterns to token types (e.g., "read" → READ token)
- Skips comments and whitespace
- Returns tokens to the parser

### parser.y
- Defines TINY grammar production rules
- Associates semantic actions with each rule
- Creates AST nodes during parsing
- Builds the complete Program AST

### main.cpp
- Calls `parse_file()` generated function from parser.y
- Passes AST to code generator
- Executes generated code on virtual machine
- Displays results

### Code Generator & VM
- **code_generator.cpp**: Visitor pattern traverses AST, emits instructions
- **virtual_machine.cpp**: Stack-based execution engine for instructions
- These phases remain independent of Lex/Yacc

## Building the Lex/Yacc Version

### Prerequisites
```bash
# macOS
brew install flex bison

# Linux (Ubuntu/Debian)
sudo apt-get install flex bison

# Windows (with MSYS2)
pacman -S flex bison
```

### Build Steps
```bash
cd tiny-codegen-cpp
mkdir build && cd build
cmake ..
make
```

### Running
```bash
# Simple example
./tiny-compiler ../examples/factorial.tiny -i 5

# Show generated code
./tiny-compiler ../examples/fibonacci.tiny -c

# Full report
./tiny-compiler ../examples/sum.tiny -r -i 1,2,3
```

## Advantages of Lex/Yacc

1. **Declarative**: Specifications are high-level and easy to understand
2. **Maintainable**: Separate lexical and syntax concerns
3. **Standard**: Industry-standard tools used in real compilers
4. **Conflict Resolution**: Automatic handling of grammar conflicts
5. **Error Recovery**: Built-in error handling and recovery

## Differences from Hand-Written Parser

| Aspect | Lex/Yacc | Hand-Written (Old) |
|--------|----------|-------------------|
| **Language** | .l and .y specs | C++ |
| **Maintenance** | Change grammar → regenerate | Modify C++ code manually |
| **Learning** | Learn Lex/Yacc syntax | Understand algorithm |
| **Error Handling** | Built-in | Manual implementation |
| **Flexibility** | Limited customization | Full control |
| **Generated Size** | Large (auto-generated) | Compact (hand-written) |

## Example TINY Program

```tiny
{ Compute factorial }
n := 5;
result := 1;
while n do
  result := result * n;
  n := n - 1;
end;
write result;
```

### Lexical Analysis Output (Lex)
```
READ, WHILE, ASSIGN, NUMBER, MUL, ETC.
```

### Syntax Analysis Output (Yacc)
```
Program
├── Assignment(n ← 5)
├── Assignment(result ← 1)
├── While(n)
│   ├── Assignment(result ← result * n)
│   └── Assignment(n ← n - 1)
└── Write(result)
```

### Generated Code
```
0: WRITE_CONST 5
1: STORE n
2: WRITE_CONST 1
3: STORE result
4: LOAD n
5: JPC 11
6: LOAD result
7: LOAD n
8: MUL
9: STORE result
...
```

## Troubleshooting

### Build Issues

**Error: `flex: command not found`**
```bash
# Install Flex/Bison (see Prerequisites above)
```

**CMake can't find Flex or Bison**
```bash
# On macOS with homebrew
cmake -DCMAKE_PREFIX_PATH=/usr/local/opt/flex:/usr/local/opt/bison ..
```

### Runtime Issues

**Parse Error: `unexpected token`**
- Check TINY syntax matches the grammar
- Ensure proper semicolon placement
- Verify keywords are lowercase

**Unrecognized character**
- The lexer encountered an unexpected character
- Check for non-ASCII characters

## Further Learning

- **Lex Manual**: `man lex` or `man flex`
- **Yacc Manual**: `man yacc` or `man bison`
- **Dragon Book**: "Compilers: Principles, Techniques, and Tools" (Aho, Lam, Sethi, Ullman)
- **Lex & Yacc Tutorial**: http://www.epaperpress.com/lexandyacc/

## License

This implementation is for educational purposes in compiler construction.
