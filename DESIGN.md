# TINY Compiler Design Documentation

## Architecture Overview

The TINY compiler follows a classic five-phase compilation pipeline:

```
Source Code
    ↓
[Lexical Analysis] → Tokens
    ↓
[Syntax Analysis] → AST
    ↓
[Semantic Analysis] → Validated AST
    ↓
[Code Generation] → Instructions
    ↓
[Virtual Machine] → Output
```

## Phase Details

### 1. Lexical Analysis (Lexer)

**File**: `include/lexer.h`, `src/lexer.cpp`

The lexer converts source text into a token stream.

**Key Components**:
- TokenType enum: Defines all token categories (KEYWORD, ID, NUMBER, OPERATOR, etc.)
- Token class: Represents individual tokens with type, value, line, column
- Lexer class: Performs tokenization

**Algorithm**:
1. Iterate through source character by character
2. Skip whitespace and comments `{ ... }`
3. Recognize keywords (READ, WRITE, IF, WHILE, THEN, ELSE, END, DO)
4. Recognize operators `:=`, `=`, `<`, `>`, `<=`, `>=`, `!=`, `+`, `-`, `*`, `/`, `%`
5. Recognize identifiers and numbers
6. Handle special characters `(`, `)`, `;`

**Error Handling**:
- Accumulates errors in errorList
- Continues tokenization to report all errors

### 2. Syntax Analysis (Parser)

**File**: `include/parser.h`, `src/parser.cpp`

The parser builds an Abstract Syntax Tree (AST) from tokens using recursive descent.

**Key Components**:
- Parser class: Implements recursive descent parsing
- Grammar methods for each production rule
- Error recovery with error message accumulation

**Grammar** (Simplified TINY):
```
program           → statement_list
statement_list    → statement { statement }
statement         → assignment | read | write | if | while
assignment        → ID := expression ;
read              → read ID ;
write             → write expression ;
if                → if expression then statement_list [ else statement_list ] end ;
while             → while expression do statement_list end ;
expression        → simple_expression [ relop simple_expression ]
simple_expression → term { addop term }
term              → factor { mulop factor }
factor            → ( expression ) | NUMBER | ID | - factor
relop             → = | < | > | <= | >= | !=
addop             → + | -
mulop             → * | / | %
```

**Design Decisions**:
- Recursive descent: Direct implementation of grammar rules as methods
- Left-recursion elimination: `E → E + T` becomes `E → T { + T }`
- Single token lookahead: `currentToken()` and `peekToken()`
- Error recovery: `expect()` method with error accumulation

**Visitor Pattern Setup**:
Each AST node has an `accept(visitor)` method enabling phase-specific processing.

### 3. Semantic Analysis

**File**: `include/symbol_table.h`, `src/symbol_table.cpp`

Though not explicitly implemented as a separate phase, semantic analysis is integrated into code generation.

**Key Components**:
- SymbolTable: Tracks declared variables
- Implicit declaration: Variables declared on first assignment/read
- Type checking: All variables are integers (no type errors possible)

**Symbol Table Design**:
```
Symbol Table
├── symbols: Map<String, SymbolInfo>
│   ├── SymbolInfo
│   │   ├── name
│   │   ├── type (INTEGER)
│   │   ├── scope
│   │   └── lineDeclared
└── errorList: Vector<String>
```

### 4. Code Generation

**File**: `include/code_generator.h`, `src/code_generator.cpp`

Generates stack machine instructions from validated AST.

**Key Components**:
- Instruction class: Represents a single instruction with opcode, argument, optional label
- CodeGenerator visitor: Traverses AST, emitting instructions
- Label generation: `generateLabel()` for control flow targets

**Instruction Set** (21 opcodes):
```
Data Transfer:
  LOAD_CONST v    → Push constant v
  LOAD_VAR x      → Push variable x
  STORE_VAR x     → Pop and store to variable x

Arithmetic:
  ADD             → Pop b, pop a, push a+b
  SUB             → Pop b, pop a, push a-b
  MUL             → Pop b, pop a, push a*b
  DIV             → Pop b, pop a, push a/b (integer)
  MOD             → Pop b, pop a, push a%b

Comparison (all pop two values, push 1 or 0):
  EQ              → a == b
  LT              → a < b
  GT              → a > b
  LE              → a <= b
  GE              → a >= b
  NE              → a != b

Logic:
  NOT             → Pop a, push (a == 0 ? 1 : 0)
  AND             → Pop b, pop a, push (a && b ? 1 : 0)
  OR              → Pop b, pop a, push (a || b ? 1 : 0)

Control Flow:
  JMP label       → Unconditional jump to label
  JMP_FALSE       → Pop value, jump if false (0)
  JMP_TRUE        → Pop value, jump if true (non-zero)

I/O:
  READ            → Read input, push value
  WRITE           → Pop and output value

Termination:
  HALT            → Stop execution
```

**Code Generation Strategy**:

For **expressions**: Generate code to leave result on stack
```c++
Binary operation a + b:
  visit(a)           // Stack: [... a]
  visit(b)           // Stack: [... a b]
  emit(ADD)          // Stack: [... a+b]
```

For **statements**: Generate code for side effects
```c++
Assignment x := expr:
  visit(expr)        // Stack: [... value]
  emit(STORE_VAR, x) // Store to variable
```

For **control flow**: Use label patching for forward jumps
```c++
If-then-else:
  visit(condition)   // Stack: [... cond]
  jmpElse = emit(JMP_FALSE)  // Emit placeholder
  generate(thenBranch)
  jmpEnd = emit(JMP)         // Emit placeholder
  patchJump(jmpElse, currentAddr)  // Set else target
  generate(elseBranch)
  patchJump(jmpEnd, currentAddr)   // Set end target
```

### 5. Virtual Machine Execution

**File**: `include/virtual_machine.h`, `src/virtual_machine.cpp`

Stack-based execution engine for generated instructions.

**Key Components**:
- Stack: Vector<int> for operands
- Memory: Map<String, int> for variables
- PC: Program counter
- Input/Output buffers

**Execution Loop**:
```
while pc < code.size() and instr != HALT:
  fetch instruction at pc
  decode and execute instruction
  pc++
```

**Stack Machine Semantics**:
- All operations work with integer stack
- Memory stores variable values
- I/O uses buffers for testing

## Design Patterns

### 1. Visitor Pattern

Used for AST traversal across multiple compilation phases.

**Structure**:
```cpp
class ASTVisitor {
    virtual void visit(Program*) = 0;
    virtual void visit(Expression*) = 0;
    // ...
};

class ASTNode {
    virtual void accept(ASTVisitor*) = 0;
};

class Program : public ASTNode {
    void accept(ASTVisitor* v) override { v->visit(this); }
};
```

**Benefits**:
- Clean separation: Each phase is independent visitor
- Easy to add new phases: Just implement visitor interface
- Code organized by concern, not by node type

### 2. Recursive Descent Parsing

Direct translation of grammar rules to parsing methods.

**Structure**:
```cpp
// Grammar: statement → assignment | read | write
ASTNodePtr parseStatement() {
    if (current().type == ID) return parseAssignmentStatement();
    if (current().type == READ) return parseReadStatement();
    if (current().type == WRITE) return parseWriteStatement();
    // ...
}
```

**Benefits**:
- Predictable, easy to understand
- Single-token lookahead sufficient
- Natural error recovery

### 3. Label Patching for Control Flow

Efficient handling of forward jumps.

**Problem**: Forward jumps don't know target address until code is generated

**Solution**: Emit placeholder jumps, patch addresses afterward

```cpp
size_t jmpElse = emit(JMP_FALSE);  // Emit placeholder
// ... generate then branch code ...
patchJump(jmpElse, currentAddr);   // Fill in target
```

**Benefits**:
- Single-pass code generation
- No need for two-pass compilation
- Efficient and elegant

## Type System

The TINY language has a single type: **integer** (32-bit signed)

**Type Rules**:
- All variables are integers
- All expressions evaluate to integers
- No type coercion necessary
- Division is integer division (floor)

## Error Handling Strategy

Errors are accumulated throughout compilation phases:

1. **Lexical Phase**: Invalid characters reported, skip and continue
2. **Syntax Phase**: Invalid token sequences reported, attempt recovery
3. **Semantic Phase**: Undefined variables or type mismatches reported
4. **Code Gen Phase**: Codegen errors reported

**Design**: Error accumulation allows reporting all errors in one pass, helping user fix multiple issues simultaneously.

## Memory Management

Uses C++17 smart pointers:

```cpp
using ASTNodePtr = std::shared_ptr<ASTNode>;
using TokenPtr = std::shared_ptr<Token>;
```

**Benefits**:
- No manual memory management
- Automatic cleanup
- Exception safe

## Extension Points

The design supports several extensions:

1. **New statement types**: Add grammar rule, parser method, visitor implementations
2. **New operators**: Add token type, lexer recognition, code generation handler
3. **New optimizations**: Add optimization visitor that rewrites AST
4. **Debug output**: Add trace visitor that prints AST structure
5. **Type system**: Enhanced with new types and type checking visitor

## Performance Characteristics

- **Lexing**: O(n) where n = source length
- **Parsing**: O(n) for recursive descent with LL(1) grammar
- **Code Gen**: O(m) where m = AST nodes
- **Execution**: O(k) where k = instructions executed

**Space Complexity**:
- Token stream: O(n)
- AST: O(m)
- Code: O(m)
- Stack: O(d) where d = expression nesting depth

## Testing Strategy

Comprehensive test suite validates:
- Lexical correctness (token recognition)
- Syntactic correctness (AST structure)
- Semantic correctness (variable scope)
- Code generation (instruction validity)
- Execution correctness (output matching)

Tests use multiple test vectors:
- Simple expressions and statements
- Complex nested structures
- Edge cases (division by zero, etc.)
- Real algorithms (factorial, fibonacci)

## Comparison with Python Version

Both implementations use identical:
- Grammar and parsing strategy
- AST structure and visitor pattern
- Instruction set and VM semantics
- Test cases and example programs

Differences:
- C++ uses smart pointers; Python uses GC
- C++ uses std::map; Python uses dict
- C++ uses std::vector; Python uses list
- C++ compiled; Python interpreted

The architectural correspondence makes it easy to verify correctness across implementations.
