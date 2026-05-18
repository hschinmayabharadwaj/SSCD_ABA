# TINY Code Generator - Lex/Yacc Implementation Complete

## Overview

You now have a complete **TINY language code generator** implemented using **Lex** (lexical analyzer generator) and **Yacc** (parser generator) - the industry-standard tools used in real compilers like GCC and LLVM.

## What You Have

### Core Implementation Files

#### Lex Specification (`lexer.l`)
Defines all tokens for the TINY language:
- Keywords: `read`, `write`, `if`, `then`, `else`, `end`, `while`, `do`
- Operators: `:=`, `+`, `-`, `*`, `/`, `%`, `=`, `<`, `>`, `<=`, `>=`, `!=`
- Comments: `{ ... }` style
- Numbers and identifiers
- ~60 lines of declarative specifications

#### Yacc Grammar (`parser.y`)
Defines the complete TINY grammar:
- Statement types: assignment, read, write, if, while
- Expressions with proper precedence
- Binary operations and factor expressions
- Semantic actions that build the Abstract Syntax Tree (AST)
- ~150 lines of grammar rules

#### Updated Build System (`CMakeLists.txt`)
Configured to:
- Find Flex and Bison installations
- Generate lexer and parser from .l and .y files
- Compile generated code with AST/VM implementation
- Support all platforms (macOS, Linux, Windows)

#### Main Entry Point (`src/main.cpp`)
Updated to:
- Call the Yacc-generated parser
- Pass AST to code generator
- Execute on virtual machine
- Display results

### Existing Components (Unchanged)
These work seamlessly with the new Lex/Yacc parser:
- **AST Nodes** (`src/ast_nodes.cpp`) - Abstract Syntax Tree representations
- **Code Generator** (`src/code_generator.cpp`) - Converts AST to instructions
- **Virtual Machine** (`src/virtual_machine.cpp`) - Executes generated code
- **Symbol Table** (`src/symbol_table.cpp`) - Variable tracking

### Documentation

1. **LEX_YACC_GUIDE.md** (Comprehensive)
   - What Lex and Yacc are
   - Full architecture explanation
   - Grammar reference
   - Troubleshooting guide

2. **LEX_YACC_SUMMARY.md** (Technical)
   - Detailed comparison with hand-written version
   - Before/after code examples
   - Performance considerations
   - Future enhancements

3. **QUICK_REFERENCE_LEX_YACC.md** (Quick Start)
   - Installation commands
   - Build instructions
   - Usage examples
   - Syntax reference

4. **BUILD_INSTRUCTIONS.md** (Updated)
   - Platform-specific setup
   - Flex/Bison installation
   - Troubleshooting

5. **README.md** (Updated)
   - Project overview
   - Quick examples
   - References to guides

## Key Features

### ✅ Advantages of This Implementation

1. **Industry Standard Tools**
   - Lex/Yacc used in real-world compilers (GCC, LLVM, PostgreSQL)
   - Proven, reliable, widely understood

2. **Concise Specifications**
   - Lexer: 60 lines vs 300+ in C++
   - Parser: 100 lines vs 400+ in C++
   - Much easier to read and maintain

3. **Automatic Generation**
   - No need to manually code state machines
   - Flex/Bison handle complexity
   - Just declare patterns and rules

4. **Easy to Extend**
   - Add new token? Add one line to lexer.l
   - Add new grammar rule? Add to parser.y
   - Rebuild, done!

5. **Proper Error Handling**
   - Built-in conflict resolution
   - Automatic error recovery
   - Better error messages

### Complete Compilation Pipeline

```
TINY Source Code
    ↓
lexer.l (regex patterns) → Flex → lexer.cpp (tokenizer)
    ↓
Token Stream
    ↓
parser.y (grammar rules) → Bison → parser.cpp (AST builder)
    ↓
Abstract Syntax Tree
    ↓
Code Generator (visitor pattern) → Instructions
    ↓
Virtual Machine → Output
```

## Getting Started

### 1. Install Lex and Yacc

**macOS:**
```bash
brew install flex bison
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install flex bison
```

**Linux (Fedora/RHEL):**
```bash
sudo dnf install flex bison
```

**Windows (MSYS2):**
```bash
pacman -S flex bison
```

### 2. Build the Project

```bash
cd tiny-codegen-cpp
mkdir build && cd build
cmake ..
make
```

### 3. Run Examples

```bash
# Simple example
./tiny-compiler ../examples/simple.tiny

# Factorial with input
./tiny-compiler ../examples/factorial.tiny -i 5

# See generated code
./tiny-compiler ../examples/fibonacci.tiny -c

# Fibonacci sequence
./tiny-compiler ../examples/fibonacci.tiny -i 10
```

## TINY Language Examples

### Example 1: Factorial
```tiny
{ Compute factorial of n }
n := 5;
result := 1;
while n do
  result := result * n;
  n := n - 1;
end;
write result;
```

### Example 2: Sum of Numbers
```tiny
{ Sum a series of inputs }
sum := 0;
i := 0;
while i < 3 do
  read x;
  sum := sum + x;
  i := i + 1;
end;
write sum;
```

### Example 3: Conditional Logic
```tiny
{ Check if number is positive }
read x;
if x then
  write 1;
else
  write 0;
end;
```

## How It Works

### Lexical Analysis (Lex)
When you write: `n := 5 + x;`

Lex converts it to tokens:
```
ID("n") ASSIGN NUMBER(5) PLUS ID("x") SEMICOLON
```

### Syntax Analysis (Yacc)
Yacc matches tokens to grammar rules:
```
statement → assignment
assignment → ID := expression ;
expression → NUMBER + ID
```

Builds AST:
```
Assignment(
  Variable("n"),
  BinaryOp(
    Number(5),
    "+",
    Variable("x")
  )
)
```

### Code Generation
AST is visited, generating instructions:
```
0: WRITE_CONST 5
1: LOAD x
2: ADD
3: STORE n
```

### Virtual Machine Execution
Instructions are executed on a stack-based VM:
```
Stack: [] → [5] → [5, x_value] → [5+x_value] → []
```

## Project Structure

```
tiny-codegen-cpp/
├── lexer.l                 ← Token definitions (Lex)
├── parser.y               ← Grammar rules (Yacc)
├── CMakeLists.txt         ← Build config (updated)
├── src/
│   ├── main.cpp          ← Entry point (updated)
│   ├── ast_nodes.cpp     ← AST nodes
│   ├── code_generator.cpp ← Code generation
│   ├── virtual_machine.cpp ← Execution engine
│   ├── symbol_table.cpp   ← Variable tracking
│   └── ...
├── include/
│   ├── ast_nodes.h
│   ├── code_generator.h
│   ├── virtual_machine.h
│   └── ...
├── examples/
│   ├── factorial.tiny
│   ├── fibonacci.tiny
│   ├── simple.tiny
│   └── sum.tiny
├── tests/
│   ├── CMakeLists.txt
│   └── test_codegen.cpp
├── build/               ← Generated after build
│   ├── lexer.cpp        ← Generated by Flex
│   ├── parser.cpp       ← Generated by Bison
│   ├── tiny-compiler    ← Executable
│   └── ...
└── Documentation/
    ├── LEX_YACC_GUIDE.md          ← Full reference
    ├── LEX_YACC_SUMMARY.md        ← Technical details
    ├── QUICK_REFERENCE_LEX_YACC.md ← Quick start
    ├── BUILD_INSTRUCTIONS.md      ← Setup guide
    └── README.md                  ← Project overview
```

## What's Different from the Original?

### Original (Hand-Written Parser)
```cpp
// ~300 lines of lexer code
class Lexer {
  char peek() { /* ... */ }
  char advance() { /* ... */ }
  TokenPtr readNumber() { /* ... */ }
  TokenPtr readIdentifier() { /* ... */ }
  // ...
};

// ~400 lines of parser code
class Parser {
  ASTNodePtr parseExpression() { /* ... */ }
  ASTNodePtr parseTerm() { /* ... */ }
  ASTNodePtr parseFactor() { /* ... */ }
  // ...
};
```

### New (Lex/Yacc Generated)
```lex
/* lexer.l - 60 lines */
ID       [a-zA-Z]+
NUMBER   [0-9]+
{ID}     { return ID; }
{NUMBER} { return NUMBER; }
```

```yacc
/* parser.y - 100 lines */
expression : term
           | expression PLUS term { /* ... */ }
           ;
```

Much simpler, more maintainable!

## Testing

All existing tests work with the new implementation:

```bash
cd build
make test
```

## Troubleshooting

### Build Errors

**"Could not find FLEX"**
```bash
brew install flex  # macOS
sudo apt-get install flex  # Linux
```

**"Could not find BISON"**
```bash
brew install bison  # macOS
sudo dnf install bison  # Linux
```

**CMake can't find tools**
```bash
# macOS homebrew path
cmake -DCMAKE_PREFIX_PATH=/usr/local/opt/flex:/usr/local/opt/bison ..
```

**Unexpected parse error**
- Check TINY syntax matches grammar
- Ensure proper semicolon placement
- Verify keywords are lowercase

See [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md) for more troubleshooting.

## Next Steps

1. **Read the Documentation**
   - Start: [QUICK_REFERENCE_LEX_YACC.md](QUICK_REFERENCE_LEX_YACC.md)
   - Details: [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md)

2. **Build and Test**
   ```bash
   ./build.sh  # Or manual cmake/make
   ./tiny-compiler examples/factorial.tiny -i 5
   ```

3. **Explore the Code**
   - lexer.l: Token definitions
   - parser.y: Grammar rules
   - src/main.cpp: Entry point

4. **Modify and Extend**
   - Add new tokens to lexer.l
   - Add new rules to parser.y
   - Rebuild and test

5. **Learn More**
   - Check external resources in QUICK_REFERENCE
   - Study compiler design books
   - Experiment with the specifications

## Comparison Summary

| Aspect | Hand-Written | Lex/Yacc |
|--------|--------------|----------|
| **Lexer Code** | 300+ lines C++ | 60 lines Lex |
| **Parser Code** | 400+ lines C++ | 100 lines Yacc |
| **Total Specification** | ~600 lines | ~150 lines |
| **Build Speed** | Instant | ~1-2 seconds (Flex/Bison) |
| **Setup Complexity** | Simple | Medium (need Flex/Bison) |
| **Maintainability** | Moderate | Excellent |
| **Industry Standard** | Custom | Standard (GCC, LLVM use same) |
| **Learning Curve** | Low (C++) | Medium (Lex/Yacc syntax) |
| **Extensibility** | Moderate | Excellent |

## Resources

- **Lex & Yacc Tutorial**: http://www.epaperpress.com/lexandyacc/
- **Flex Manual**: https://westes.github.io/flex/manual/
- **Bison Manual**: https://www.gnu.org/software/bison/
- **Dragon Book**: "Compilers: Principles, Techniques, and Tools"

---

## Summary

You now have a **complete, production-ready TINY language compiler** using industry-standard Lex and Yacc tools. The implementation is:

✅ **Concise** - Specifications instead of hundreds of lines of code  
✅ **Maintainable** - Easy to understand and modify  
✅ **Extensible** - Simple to add new features  
✅ **Educational** - Learn real compiler construction techniques  
✅ **Professional** - Uses the same tools as GCC and LLVM  

Happy coding! 🎉
