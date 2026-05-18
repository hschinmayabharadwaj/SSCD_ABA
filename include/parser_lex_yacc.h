// Parser header for Lex/Yacc implementation
#pragma once

#include <memory>
#include "common.h"
#include "ast_nodes.h"

namespace tiny {
    // Forward declaration
    class Program;
}

// Parse a file and return the AST
std::shared_ptr<tiny::Program> parse_file(const char* filename);

#endif
