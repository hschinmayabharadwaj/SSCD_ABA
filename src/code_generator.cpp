// Code generator implementation
#include "../include/code_generator.h"
#include <sstream>
#include <iomanip>
#include <map>

namespace tiny {
    CodeGenerator::CodeGenerator() : labelCounter(0) {}

    String CodeGenerator::generateLabel() {
        labelCounter++;
        std::stringstream ss;
        ss << "L" << labelCounter;
        return ss.str();
    }

    size_t CodeGenerator::emit(OpCode op, const String& arg) {
        code.push_back(std::make_unique<Instruction>(op, arg));
        return code.size() - 1;
    }

    size_t CodeGenerator::emitLabel(const String& label) {
        // Mark the current position with a label - don't emit any instruction
        size_t pos = code.size();
        labels[label] = pos;
        return pos;
    }

    void CodeGenerator::patchJump(size_t jumpAddr, size_t targetAddr) {
        if (targetAddr < code.size() && !code[targetAddr]->label.empty()) {
            code[jumpAddr]->arg = code[targetAddr]->label;
        } else {
            std::stringstream ss;
            ss << targetAddr;
            code[jumpAddr]->arg = ss.str();
        }
    }

    void CodeGenerator::patchJumpToLabel(size_t jumpAddr, const String& label) {
        if (labels.find(label) != labels.end()) {
            std::stringstream ss;
            ss << labels[label];
            code[jumpAddr]->arg = ss.str();
        } else {
            code[jumpAddr]->arg = label;  // Fallback: store label name
        }
    }

    InstructionVec CodeGenerator::generate(ASTNode* node) {
        code.clear();
        errorList.clear();
        
        if (node) {
            node->accept(this);
        }
        
        emit(OpCode::HALT);
        return std::move(code);
    }

    String CodeGenerator::getCodeString() const {
        std::stringstream ss;
        ss << "Generated Code:\n";
        ss << "============================================================\n";
        
        for (size_t i = 0; i < code.size(); ++i) {
            std::stringstream index;
            index << i << ":";
            ss << std::left << std::setw(5) << index.str() << " " << code[i]->toString() << "\n";
        }
        
        return ss.str();
    }

    void CodeGenerator::visit(Program* node) {
        for (const auto& stmt : node->statements) {
            if (stmt) {
                stmt->accept(this);
            }
        }
    }

    void CodeGenerator::visit(StatementList* node) {
        for (const auto& stmt : node->statements) {
            if (stmt) {
                stmt->accept(this);
            }
        }
    }

    void CodeGenerator::visit(AssignmentStatement* node) {
        node->expression->accept(this);
        symbolTable.declareUsed(node->name);
        emit(OpCode::STORE_VAR, node->name);
    }

    void CodeGenerator::visit(ReadStatement* node) {
        symbolTable.declareUsed(node->name);
        emit(OpCode::READ);
        emit(OpCode::STORE_VAR, node->name);
    }

    void CodeGenerator::visit(WriteStatement* node) {
        node->expression->accept(this);
        emit(OpCode::WRITE);
    }

    void CodeGenerator::visit(IfStatement* node) {
        node->condition->accept(this);
        
        size_t jmpElse = emit(OpCode::JMP_FALSE);
        
        for (const auto& stmt : node->thenBranch) {
            if (stmt) {
                stmt->accept(this);
            }
        }
        
        if (!node->elseBranch.empty()) {
            size_t jmpEnd = emit(OpCode::JMP);
            
            String labelElse = generateLabel();
            emitLabel(labelElse);
            patchJumpToLabel(jmpElse, labelElse);
            
            for (const auto& stmt : node->elseBranch) {
                if (stmt) {
                    stmt->accept(this);
                }
            }
            
            String labelEnd = generateLabel();
            emitLabel(labelEnd);
            patchJumpToLabel(jmpEnd, labelEnd);
        } else {
            String labelEnd = generateLabel();
            emitLabel(labelEnd);
            patchJumpToLabel(jmpElse, labelEnd);
        }
    }

    void CodeGenerator::visit(WhileStatement* node) {
        String labelStart = generateLabel();
        size_t loopStartPos = emitLabel(labelStart);
        
        node->condition->accept(this);
        
        size_t jmpEnd = emit(OpCode::JMP_FALSE);
        
        for (const auto& stmt : node->body) {
            if (stmt) {
                stmt->accept(this);
            }
        }
        
        size_t jmpBack = emit(OpCode::JMP);
        patchJumpToLabel(jmpBack, labelStart);
        
        String labelEnd = generateLabel();
        emitLabel(labelEnd);
        patchJumpToLabel(jmpEnd, labelEnd);
    }

    void CodeGenerator::visit(Expression* node) {
        node->expression->accept(this);
    }

    void CodeGenerator::visit(BinaryOp* node) {
        node->left->accept(this);
        node->right->accept(this);
        
        static const std::map<String, OpCode> opMap = {
            {"+", OpCode::ADD},
            {"-", OpCode::SUB},
            {"*", OpCode::MUL},
            {"/", OpCode::DIV},
            {"%", OpCode::MOD},
            {"=", OpCode::EQ},
            {"<", OpCode::LT},
            {">", OpCode::GT},
            {"<=", OpCode::LE},
            {">=", OpCode::GE},
            {"!=", OpCode::NE}
        };
        
        auto it = opMap.find(node->op);
        if (it != opMap.end()) {
            emit(it->second);
        } else {
            errorList.push_back("Unknown operator: " + node->op);
        }
    }

    void CodeGenerator::visit(UnaryOp* node) {
        node->operand->accept(this);
        
        if (node->op == "-") {
            emit(OpCode::LOAD_CONST, "0");
            emit(OpCode::SUB);
        } else if (node->op == "not") {
            emit(OpCode::NOT);
        } else {
            errorList.push_back("Unknown unary operator: " + node->op);
        }
    }

    void CodeGenerator::visit(Number* node) {
        emit(OpCode::LOAD_CONST, std::to_string(node->value));
    }

    void CodeGenerator::visit(Identifier* node) {
        symbolTable.declareUsed(node->name);
        emit(OpCode::LOAD_VAR, node->name);
    }
}
