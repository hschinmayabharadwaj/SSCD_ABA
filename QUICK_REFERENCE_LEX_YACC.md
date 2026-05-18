# Quick Reference: Lex/Yacc TINY Compiler

## Installation (One-Time Setup)

### macOS
```bash
brew install flex bison
```

### Ubuntu/Debian
```bash
sudo apt-get install flex bison
```

### Fedora/RHEL
```bash
sudo dnf install flex bison
```

### Windows (MSYS2)
```bash
pacman -S flex bison
```

## Building

```bash
cd tiny-codegen-cpp
mkdir build && cd build
cmake ..
make
```

## Running Examples

### Simple Program
```bash
./tiny-compiler ../examples/simple.tiny
```

### With Input
```bash
./tiny-compiler ../examples/factorial.tiny -i 5
```

### Show Generated Code
```bash
./tiny-compiler ../examples/fibonacci.tiny -c
```

### Full Report
```bash
./tiny-compiler ../examples/sum.tiny -r
```

## Project Structure

```
lexer.l          ← Token patterns (Lex)
parser.y         ← Grammar rules (Yacc)
↓
[Flex] → lexer.cpp (generated)
[Bison] → parser.cpp, parser.hpp (generated)
↓
src/main.cpp     ← Calls generated parser
src/ast_nodes.cpp
src/code_generator.cpp
src/virtual_machine.cpp
↓
./tiny-compiler  ← Final executable
```

## TINY Language Syntax

```tiny
{ Comments: anything in braces }

{ Variables are declared implicitly }
x := 5;          { Assignment }
y := x + 10;     { Arithmetic }

read z;          { Input }
write y;         { Output }

{ Conditionals }
if x > 0 then
  write x;
else
  write 0;
end;

{ Loops }
while x do
  x := x - 1;
end;
```

## Operators

| Type | Operators |
|------|-----------|
| Arithmetic | `+`, `-`, `*`, `/`, `%` |
| Comparison | `=`, `<`, `>`, `<=`, `>=`, `!=` |
| Assignment | `:=` |

## What is Lex/Yacc?

- **Lex**: Converts regular expressions → Tokenizer (lexer.cpp)
- **Yacc**: Converts grammar rules → Parser (parser.cpp)
- Advantages: Concise, maintainable, industry-standard
- Used in: GCC, LLVM, PostgreSQL, and many others

## File Descriptions

| File | Purpose |
|------|---------|
| `lexer.l` | Defines tokens (keywords, operators, numbers, IDs) |
| `parser.y` | Defines grammar rules and AST construction |
| `src/main.cpp` | Entry point, calls generated parser |
| `src/code_generator.cpp` | Converts AST to machine instructions |
| `src/virtual_machine.cpp` | Executes generated instructions |

## Editing the Compiler

### Add New Keyword
Edit `lexer.l`:
```lex
"newkeyword"    { return NEWKEYWORD; }
```

### Add New Grammar Rule
Edit `parser.y`:
```yacc
statement : NEW_RULE action SEMICOLON
            { /* AST construction */ }
          ;
```

## Troubleshooting

| Problem | Solution |
|---------|----------|
| `flex: command not found` | Install: `brew install flex` |
| `bison: command not found` | Install: `brew install bison` |
| CMake can't find Flex/Bison | `cmake -DCMAKE_PREFIX_PATH=/usr/local/opt/flex:/usr/local/opt/bison ..` |
| Build fails | Clean: `rm -rf build && mkdir build && cd build` |
| Tests fail | Run: `cd build && make test` |

## Documentation

- **Full Guide**: [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md)
- **Summary**: [LEX_YACC_SUMMARY.md](LEX_YACC_SUMMARY.md)
- **Build**: [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md)
- **TINY Design**: [DESIGN.md](DESIGN.md)

## Key Differences from Original

| Aspect | Original | Lex/Yacc |
|--------|----------|----------|
| Lexer Code | 300+ lines C++ | 60 lines regex |
| Parser Code | 400+ lines C++ | 100 lines grammar |
| Build | No external tools | Requires Flex/Bison |
| Maintenance | Edit C++ files | Edit .l and .y |
| Learning | Study C++ code | Learn Lex/Yacc |

## Next Steps

1. Try building: `./build.sh` or `make`
2. Run examples: `./tiny-compiler examples/factorial.tiny -i 5`
3. Read guide: [LEX_YACC_GUIDE.md](LEX_YACC_GUIDE.md)
4. Modify: Edit lexer.l or parser.y, then rebuild

## External Resources

- Lex/Yacc Tutorial: http://www.epaperpress.com/lexandyacc/
- Flex Documentation: https://westes.github.io/flex/manual/
- Bison Documentation: https://www.gnu.org/software/bison/manual/
- Dragon Book (classic): https://en.wikipedia.org/wiki/Compilers:_Principles,_Techniques,_and_Tools
