// AST nodes implementation
#include "../include/ast_nodes.h"

namespace tiny {
    void Program::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void StatementList::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void AssignmentStatement::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void ReadStatement::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void WriteStatement::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void IfStatement::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void WhileStatement::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void BinaryOp::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void UnaryOp::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void Number::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void Identifier::accept(ASTVisitor* visitor) { visitor->visit(this); }
    void Expression::accept(ASTVisitor* visitor) { visitor->visit(this); }
}
