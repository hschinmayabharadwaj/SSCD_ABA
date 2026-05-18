// Code generator for TINY language
#pragma once

#include "common.h"
#include "ast_nodes.h"
#include "instruction.h"
#include "symbol_table.h"
#include <vector>
#include <memory>

namespace tiny {
    class CodeGenerator : public ASTVisitor {
    private:
        InstructionVec code;
        SymbolTable symbolTable;
        int labelCounter;
        Strings errorList;
        std::map<String, size_t> labels;  // Map label names to instruction positions

        String generateLabel();
        size_t emitLabel(const String& label);
        void patchJump(size_t jumpAddr, size_t targetAddr);
        void patchJumpToLabel(size_t jumpAddr, const String& label);

    public:
        CodeGenerator();
        
        size_t emit(OpCode op, const String& arg = "");
        InstructionVec generate(ASTNode* node);
        InstructionVec& getCode() { return code; }
        SymbolTable& getSymbolTable() { return symbolTable; }
        const Strings& getErrors() const { return errorList; }
        bool hasErrors() const { return !errorList.empty(); }
        
        String getCodeString() const;
        
        // Visitor methods
        void visit(Program* node) override;
        void visit(StatementList* node) override;
        void visit(AssignmentStatement* node) override;
        void visit(ReadStatement* node) override;
        void visit(WriteStatement* node) override;
        void visit(IfStatement* node) override;
        void visit(WhileStatement* node) override;
        void visit(BinaryOp* node) override;
        void visit(UnaryOp* node) override;
        void visit(Number* node) override;
        void visit(Identifier* node) override;
        void visit(Expression* node) override;
    };
}
