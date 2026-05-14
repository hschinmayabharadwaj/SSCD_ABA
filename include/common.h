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

    // Token types enumeration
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

    // Symbol types
    enum class SymbolType {
        INTEGER, FUNCTION
    };

    // AST Node types
    enum class NodeType {
        PROGRAM, STATEMENT_LIST, ASSIGN_STMT, READ_STMT, WRITE_STMT,
        IF_STMT, WHILE_STMT, BINARY_OP, UNARY_OP, NUMBER, IDENTIFIER, EXPRESSION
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
}
