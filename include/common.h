// Common header with shared definitions and includes
#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <variant>
#include <optional>
#include <functional>

// Global type aliases for basic types (outside namespace)
using String = std::string;
using StringVector = std::vector<String>;
using Strings = std::vector<std::string>;

// Namespace for TINY language
namespace tiny {
    // Smart pointers
    template<typename T>
    using Unique = std::unique_ptr<T>;
    template<typename T>
    using Shared = std::shared_ptr<T>;

    // Forward declarations
    class ASTNode;
    class Instruction;

    using ASTNodePtr = Shared<ASTNode>;
    using InstructionPtr = Unique<Instruction>;
    using InstructionVec = std::vector<InstructionPtr>;

    // Bison defines token names as macros (e.g. #define NUMBER 281), which clash
    // with our enums when parser.cpp includes this header. Undef them temporarily.
#ifdef YYBISON
#pragma push_macro("MUL")
#undef MUL
#pragma push_macro("DIV")
#undef DIV
#pragma push_macro("MOD")
#undef MOD
#pragma push_macro("EQ")
#undef EQ
#pragma push_macro("LT")
#undef LT
#pragma push_macro("GT")
#undef GT
#pragma push_macro("LE")
#undef LE
#pragma push_macro("GE")
#undef GE
#pragma push_macro("NE")
#undef NE
#pragma push_macro("READ")
#undef READ
#pragma push_macro("WRITE")
#undef WRITE
#endif

#ifndef YYBISON
    // Token types (hand-written lexer only; Bison uses yytokentype instead)
    enum class TokenType {
        // Literals
        NUMBER, ID,
        // Keywords
        READ, WRITE, IF, THEN, ELSE, END, WHILE, DO,
        // Operators
        ASSIGN, PLUS, MINUS, MUL, DIV, MOD,
        // Comparisons
        EQ, LT, GT, LE, GE, NE,
        // Delimiters
        LPAREN, RPAREN, SEMICOLON,
        // Special
        EOF_TOKEN, NEWLINE
    };
#endif

    // Symbol types
    enum class SymbolType {
        INTEGER, FUNCTION
    };

    // AST Node types
    enum class NodeType {
        PROGRAM, STATEMENT_LIST, ASSIGN_STMT, READ_STMT, WRITE_STMT,
        IF_STMT, WHILE_STMT, BINARY_OP, UNARY_OP, NUM_LITERAL, IDENTIFIER, EXPRESSION
    };

    // Instruction opcodes
    enum class OpCode {
        LOAD_CONST, LOAD_VAR, STORE_VAR,
        ADD, SUB, MUL, DIV, MOD,
        EQ, LT, GT, LE, GE, NE,
        NOT, AND, OR,
        JMP, JMP_FALSE, JMP_TRUE,
        READ, WRITE,
        HALT
    };

    // Utility function to convert OpCode to string
    inline String opCodeToString(OpCode op) {
        switch (op) {
            case OpCode::LOAD_CONST: return "LOAD_CONST";
            case OpCode::LOAD_VAR: return "LOAD_VAR";
            case OpCode::STORE_VAR: return "STORE_VAR";
            case OpCode::ADD: return "ADD";
            case OpCode::SUB: return "SUB";
            case OpCode::MUL: return "MUL";
            case OpCode::DIV: return "DIV";
            case OpCode::MOD: return "MOD";
            case OpCode::EQ: return "EQ";
            case OpCode::LT: return "LT";
            case OpCode::GT: return "GT";
            case OpCode::LE: return "LE";
            case OpCode::GE: return "GE";
            case OpCode::NE: return "NE";
            case OpCode::NOT: return "NOT";
            case OpCode::AND: return "AND";
            case OpCode::OR: return "OR";
            case OpCode::JMP: return "JMP";
            case OpCode::JMP_FALSE: return "JMP_FALSE";
            case OpCode::JMP_TRUE: return "JMP_TRUE";
            case OpCode::READ: return "READ";
            case OpCode::WRITE: return "WRITE";
            case OpCode::HALT: return "HALT";
        }
        return "UNKNOWN";
    }

#ifdef YYBISON
#pragma pop_macro("WRITE")
#pragma pop_macro("READ")
#pragma pop_macro("NE")
#pragma pop_macro("GE")
#pragma pop_macro("LE")
#pragma pop_macro("GT")
#pragma pop_macro("LT")
#pragma pop_macro("EQ")
#pragma pop_macro("MOD")
#pragma pop_macro("DIV")
#pragma pop_macro("MUL")
#endif
}
