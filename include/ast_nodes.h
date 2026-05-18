// Abstract Syntax Tree node definitions
#pragma once

#include "common.h"
#include <memory>
#include <vector>

namespace tiny {
    // Forward declarations
    class ASTVisitor;

    // Base class for all AST nodes
    class ASTNode {
    public:
        NodeType nodeType;
        int lineNo;

        ASTNode(NodeType nodeType, int lineNo = 0)
            : nodeType(nodeType), lineNo(lineNo) {}

        virtual ~ASTNode() = default;
        virtual void accept(ASTVisitor* visitor) = 0;
        virtual String toString() const = 0;
    };

    // Program node - root of AST
    class Program : public ASTNode {
    public:
        std::vector<ASTNodePtr> statements;

        Program(const std::vector<ASTNodePtr>& statements)
            : ASTNode(NodeType::PROGRAM), statements(statements) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "Program"; }
    };

    // Statement list
    class StatementList : public ASTNode {
    public:
        std::vector<ASTNodePtr> statements;

        StatementList(const std::vector<ASTNodePtr>& statements)
            : ASTNode(NodeType::STATEMENT_LIST), statements(statements) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "StatementList"; }
    };

    // Assignment statement: ID := expression
    class AssignmentStatement : public ASTNode {
    public:
        String name;
        ASTNodePtr expression;

        AssignmentStatement(const String& name, ASTNodePtr expression, int lineNo = 0)
            : ASTNode(NodeType::ASSIGN_STMT, lineNo), name(name), expression(expression) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "AssignmentStatement(" + name + ")"; }
    };

    // Read statement: READ ID
    class ReadStatement : public ASTNode {
    public:
        String name;

        ReadStatement(const String& name, int lineNo = 0)
            : ASTNode(NodeType::READ_STMT, lineNo), name(name) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "ReadStatement(" + name + ")"; }
    };

    // Write statement: WRITE expression
    class WriteStatement : public ASTNode {
    public:
        ASTNodePtr expression;

        WriteStatement(ASTNodePtr expression, int lineNo = 0)
            : ASTNode(NodeType::WRITE_STMT, lineNo), expression(expression) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "WriteStatement"; }
    };

    // If statement: IF expression THEN statements [ELSE statements] END
    class IfStatement : public ASTNode {
    public:
        ASTNodePtr condition;
        std::vector<ASTNodePtr> thenBranch;
        std::vector<ASTNodePtr> elseBranch;

        IfStatement(ASTNodePtr condition, 
                   const std::vector<ASTNodePtr>& thenBranch,
                   const std::vector<ASTNodePtr>& elseBranch = {},
                   int lineNo = 0)
            : ASTNode(NodeType::IF_STMT, lineNo),
              condition(condition),
              thenBranch(thenBranch),
              elseBranch(elseBranch) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "IfStatement"; }
    };

    // While statement: WHILE expression DO statements END
    class WhileStatement : public ASTNode {
    public:
        ASTNodePtr condition;
        std::vector<ASTNodePtr> body;

        WhileStatement(ASTNodePtr condition, const std::vector<ASTNodePtr>& body, int lineNo = 0)
            : ASTNode(NodeType::WHILE_STMT, lineNo), condition(condition), body(body) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "WhileStatement"; }
    };

    // Binary operation
    class BinaryOp : public ASTNode {
    public:
        String op;
        ASTNodePtr left;
        ASTNodePtr right;

        BinaryOp(const String& op, ASTNodePtr left, ASTNodePtr right, int lineNo = 0)
            : ASTNode(NodeType::BINARY_OP, lineNo), op(op), left(left), right(right) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "BinaryOp(" + op + ")"; }
    };

    // Unary operation
    class UnaryOp : public ASTNode {
    public:
        String op;
        ASTNodePtr operand;

        UnaryOp(const String& op, ASTNodePtr operand, int lineNo = 0)
            : ASTNode(NodeType::UNARY_OP, lineNo), op(op), operand(operand) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "UnaryOp(" + op + ")"; }
    };

    // Number literal
    class Number : public ASTNode {
    public:
        int value;

        Number(int value, int lineNo = 0)
            : ASTNode(NodeType::NUM_LITERAL, lineNo), value(value) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "Number(" + std::to_string(value) + ")"; }
    };

    // Identifier (variable reference)
    class Identifier : public ASTNode {
    public:
        String name;

        Identifier(const String& name, int lineNo = 0)
            : ASTNode(NodeType::IDENTIFIER, lineNo), name(name) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "Identifier(" + name + ")"; }
    };

    // Expression
    class Expression : public ASTNode {
    public:
        ASTNodePtr expression;

        Expression(ASTNodePtr expression, int lineNo = 0)
            : ASTNode(NodeType::EXPRESSION, lineNo), expression(expression) {}

        void accept(ASTVisitor* visitor) override;
        String toString() const override { return "Expression"; }
    };

    // Visitor interface
    class ASTVisitor {
    public:
        virtual ~ASTVisitor() = default;
        virtual void visit(Program* node) = 0;
        virtual void visit(StatementList* node) = 0;
        virtual void visit(AssignmentStatement* node) = 0;
        virtual void visit(ReadStatement* node) = 0;
        virtual void visit(WriteStatement* node) = 0;
        virtual void visit(IfStatement* node) = 0;
        virtual void visit(WhileStatement* node) = 0;
        virtual void visit(BinaryOp* node) = 0;
        virtual void visit(UnaryOp* node) = 0;
        virtual void visit(Number* node) = 0;
        virtual void visit(Identifier* node) = 0;
        virtual void visit(Expression* node) = 0;
    };
}
