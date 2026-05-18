// Parser types for Lex/Yacc compatibility
#pragma once

#include <memory>
#include <vector>
#include <string>

namespace tiny {
    class ASTNode;
    class Program;
    
    using ASTNodePtr = std::shared_ptr<ASTNode>;
}
