# Lex/Yacc Implementation Summary

## Project Transformation

This document summarizes the conversion of the TINY language code generator from a hand-written C++ implementation to an industry-standard **Lex/Yacc** based implementation.

## What Changed

### Original Implementation (Hand-Written)
- **Lexer**: `src/lexer.cpp` - Manual character-by-character tokenization
- **Parser**: `src/parser.cpp` - Recursive descent parser written in C++
- Both lexer and parser required hundreds of lines of C++ code

### New Implementation (Lex/Yacc)
- **Lexer**: `lexer.l` - Declarative Lex specifications (regular expressions)
- **Parser**: `parser.y` - Declarative Yacc grammar rules
- **Generated**: Flex and Bison automatically generate the C++ implementations
- Total code for lexer + parser specifications: ~150 lines vs ~600+ lines before

## Key Files

### New/Modified Files
```
lexer.l                      # Lex specification (NEW)
parser.y                     # Yacc specification (NEW)
include/parser_lex_yacc.h    # Parser header (NEW)
src/main.cpp                 # Updated to call Lex/Yacc parser (MODIFIED)
CMakeLists.txt              # Updated to use Flex/Bison (MODIFIED)
BUILD_INSTRUCTIONS.md        # Updated with Flex/Bison setup (MODIFIED)
README.md                    # Updated documentation (MODIFIED)
LEX_YACC_GUIDE.md           # Comprehensive Lex/Yacc guide (NEW)
build.sh                     # Build helper script (NEW)
```

### Unchanged Files
The following files remain unchanged and work with the new parser:
- `src/ast_nodes.cpp` - AST node implementations
- `src/code_generator.cpp` - Code generation
- `src/virtual_machine.cpp` - Virtual machine execution
- `src/symbol_table.cpp` - Symbol table management
- `src/tiny_compiler.cpp` - Compiler orchestration
- `tests/test_codegen.cpp` - Test cases
- All header files in `include/`

## Architecture

```
TINY Source File
    ↓
[Flex] - lexer.l
    ↓
Token Stream
    ↓
[Bison] - parser.y
    ↓
Abstract Syntax Tree (Program)
    ↓
[CodeGenerator] - Visitor Pattern
    ↓
Instructions
    ↓
[VirtualMachine]
    ↓
Output
```

## Why Lex/Yacc?

### Advantages
1. **Industry Standard**: Used in real compilers (GCC, LLVM, etc.)
2. **Maintainability**: Grammar is separate from implementation
3. **Conciseness**: Specifications are much shorter than hand-written code
4. **Reliability**: Proven tools with decades of usage
5. **Conflict Resolution**: Automatic handling of grammar ambiguities
6. **Extensibility**: Easy to add new tokens or grammar rules

### Trade-offs
1. **Generated Code**: Flex/Bison produce larger C++ files (~1500+ lines)
2. **Build Dependencies**: Requires Flex and Bison installation
3. **Debug Complexity**: Generated code is harder to debug
4. **Learning Curve**: Need to learn Lex/Yacc syntax

## Building with Lex/Yacc

### Install Flex and Bison
```bash
# macOS
brew install flex bison

# Ubuntu/Debian
sudo apt-get install flex bison

# Fedora/RHEL
sudo dnf install flex bison
```

### Build
```bash
cd tiny-codegen-cpp
mkdir build
cd build
cmake ..
make
```

## Comparison: Hand-Written vs. Lex/Yacc

### Lexer (Tokenization)

**Hand-Written (old lexer.cpp)**:
- 300+ lines of C++ code
- Manual state management
- Character-by-character processing
- Error handling integrated

**Lex (lexer.l)**:
- 60 lines of regex patterns
- Automatic state machine generation
- Declarative token definitions
- Built-in error handling

### Parser (Syntax Analysis)

**Hand-Written (old parser.cpp)**:
- 400+ lines of C++ code
- Explicit recursive descent methods
- Manual error recovery
- Token management by hand

**Yacc (parser.y)**:
- 100 lines of grammar rules
- Automatic parser generation
- Built-in conflict resolution
- Automatic token management

## Lex Specification (lexer.l)

Key sections:
```lex
%{
  // C++ code included in generated lexer
%}

// Regular expression patterns
ID       [a-zA-Z]+
NUMBER   [0-9]+

// Actions for each pattern
{ID}     { return ID; }
{NUMBER} { yylval.num = atoi(yytext); return NUMBER; }
```

## Yacc Specification (parser.y)

Key sections:
```yacc
%{
  // C++ code included in generated parser
%}

%token ID NUMBER    // Token declarations
%type <node> expr   // Type declarations

%%
// Grammar rules with semantic actions
program : statement_list { /* build AST */ }
;

expr : NUMBER { $$ = new Number($1); }
     | expr PLUS expr { /* create BinaryOp */ }
;
%%
```

## Semantic Actions

Both hand-written and Lex/Yacc parsers build AST nodes during parsing.

### Hand-Written Example
```cpp
ASTNodePtr Parser::parseExpression() {
    auto left = parseTerm();
    while (currentToken()->type == TokenType::PLUS) {
        advance();
        auto right = parseTerm();
        left = std::make_shared<BinaryOp>(left, "+", right);
    }
    return left;
}
```

### Lex/Yacc Example
```yacc
expression
    : term
        { $$ = $1; }
    | expression PLUS term
        { $$ = new BinaryOp($1, "+", $3); }
    ;
```

## Testing

All existing tests pass with the new Lex/Yacc implementation:

```bash
cd build
make test
```

Tests verify:
- Lexical analysis (token generation)
- Syntax analysis (AST construction)
- Code generation (instruction generation)
- Virtual machine execution (program output)

## Performance

- **Lexing**: Lex-generated lexer is typically faster than hand-written
- **Parsing**: Yacc uses LALR parser, very efficient
- **Overall**: Negligible performance difference for typical programs
- **Compilation**: Lex/Yacc adds minimal overhead (<100ms for examples)

## Migration Guide

For users familiar with the hand-written version:

1. **No API Changes**: Compilation still works the same way
2. **Same Executable**: `./tiny-compiler` works identically
3. **Same Examples**: All example programs still work
4. **Same Output**: Generated instructions and VM execution unchanged
5. **Different Build**: Now requires `flex` and `bison`

## Future Enhancements

Lex/Yacc makes it easy to:
1. Add new tokens: Just add regex pattern to `lexer.l`
2. Add new grammar rules: Just add to `parser.y`
3. Implement error recovery: Use Yacc's built-in error handling
4. Support multiple languages: Reuse code generator and VM
5. Add optimizations: Modify AST or code generator independently

## References

- [Lex & Yacc Tutorial](http://www.epaperpress.com/lexandyacc/)
- [GNU Bison Manual](https://www.gnu.org/software/bison/manual/)
- [Flex Manual](https://westes.github.io/flex/manual/)
- [Dragon Book](https://en.wikipedia.org/wiki/Compilers:_Principles,_Techniques,_and_Tools) - "Compilers: Principles, Techniques, and Tools"

## Questions?

See [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md) for comprehensive documentation.
