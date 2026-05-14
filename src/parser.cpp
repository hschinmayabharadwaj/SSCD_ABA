// Parser implementation
#include "../include/parser.h"
#include <sstream>

namespace tiny {
    // Helper template to cast derived shared_ptr to base shared_ptr
    template<typename Derived, typename Base>
    std::shared_ptr<Base> upcast_shared_ptr(std::shared_ptr<Derived> derived) {
        return std::static_pointer_cast<Base>(derived);
    }
    Parser::Parser(const TokenVector& tokens)
        : tokens(tokens), pos(0) {}

    TokenPtr Parser::currentToken() {
        if (pos < tokens.size()) {
            return tokens[pos];
        }
        return tokens.back(); // EOF token
    }

    TokenPtr Parser::peekToken(size_t offset) {
        size_t p = pos + offset;
        if (p < tokens.size()) {
            return tokens[p];
        }
        return tokens.back();
    }

    TokenPtr Parser::advance() {
        TokenPtr token = currentToken();
        if (currentToken()->type != TokenType::EOF_TOKEN) {
            pos++;
        }
        return token;
    }

    bool Parser::expect(TokenType type) {
        if (currentToken()->type == type) {
            advance();
            return true;
        }
        std::stringstream ss;
        ss << "Expected token type " << static_cast<int>(type);
        addError(ss.str());
        return false;
    }

    void Parser::addError(const String& message) {
        std::stringstream ss;
        ss << "Line " << currentToken()->line << ", Col " << currentToken()->col << ": " << message;
        errorList.push_back(ss.str());
    }

    std::shared_ptr<Program> Parser::parse() {
        try {
            return parseProgram();
        } catch (const std::exception& e) {
            addError(e.what());
            return nullptr;
        }
    }

    std::shared_ptr<Program> Parser::parseProgram() {
        auto statements = parseStatementList();
        return std::make_shared<Program>(statements);
    }

    std::vector<ASTNodePtr> Parser::parseStatementList() {
        std::vector<ASTNodePtr> statements;
        
        while (currentToken()->type != TokenType::EOF_TOKEN &&
               currentToken()->type != TokenType::END &&
               currentToken()->type != TokenType::ELSE) {
            auto stmt = parseStatement();
            if (stmt) {
                statements.push_back(stmt);
            }
        }
        
        return statements;
    }

    ASTNodePtr Parser::parseStatement() {
        TokenType type = currentToken()->type;
        
        if (type == TokenType::READ) {
            return parseReadStatement();
        } else if (type == TokenType::WRITE) {
            return parseWriteStatement();
        } else if (type == TokenType::IF) {
            return parseIfStatement();
        } else if (type == TokenType::WHILE) {
            return parseWhileStatement();
        } else if (type == TokenType::ID) {
            return parseAssignmentStatement();
        } else if (type == TokenType::SEMICOLON) {
            advance();
            return nullptr;
        } else {
            addError("Unexpected token in statement");
            advance();
            return nullptr;
        }
    }

    ASTNodePtr Parser::parseAssignmentStatement() {
        TokenPtr nameToken = currentToken();
        if (nameToken->type != TokenType::ID) {
            addError("Expected identifier");
            return nullptr;
        }
        
        String name = nameToken->value;
        int lineNo = nameToken->line;
        advance();
        
        if (!expect(TokenType::ASSIGN)) {
            return nullptr;
        }
        
        auto expr = parseExpression();
        if (!expr) {
            return nullptr;
        }
        
        if (currentToken()->type == TokenType::SEMICOLON) {
            advance();
        }
        
        return upcast_shared_ptr<AssignmentStatement, ASTNode>(std::make_shared<AssignmentStatement>(name, expr, lineNo));
    }

    ASTNodePtr Parser::parseReadStatement() {
        int lineNo = currentToken()->line;
        advance(); // consume READ
        
        if (currentToken()->type != TokenType::ID) {
            addError("Expected identifier after READ");
            return nullptr;
        }
        
        String name = currentToken()->value;
        advance();
        
        if (currentToken()->type == TokenType::SEMICOLON) {
            advance();
        }
        
        return upcast_shared_ptr<ReadStatement, ASTNode>(std::make_shared<ReadStatement>(name, lineNo));
    }

    ASTNodePtr Parser::parseWriteStatement() {
        int lineNo = currentToken()->line;
        advance(); // consume WRITE
        
        auto expr = parseExpression();
        if (!expr) {
            return nullptr;
        }
        
        if (currentToken()->type == TokenType::SEMICOLON) {
            advance();
        }
        
        return upcast_shared_ptr<WriteStatement, ASTNode>(std::make_shared<WriteStatement>(expr, lineNo));
    }

    ASTNodePtr Parser::parseIfStatement() {
        int lineNo = currentToken()->line;
        advance(); // consume IF
        
        auto condition = parseExpression();
        if (!condition) {
            return nullptr;
        }
        
        if (!expect(TokenType::THEN)) {
            return nullptr;
        }
        
        auto thenBranch = parseStatementList();
        
        std::vector<ASTNodePtr> elseBranch;
        if (currentToken()->type == TokenType::ELSE) {
            advance();
            elseBranch = parseStatementList();
        }
        
        if (!expect(TokenType::END)) {
            return nullptr;
        }
        
        if (currentToken()->type == TokenType::SEMICOLON) {
            advance();
        }
        
        return upcast_shared_ptr<IfStatement, ASTNode>(std::make_shared<IfStatement>(condition, thenBranch, elseBranch, lineNo));
    }

    ASTNodePtr Parser::parseWhileStatement() {
        int lineNo = currentToken()->line;
        advance(); // consume WHILE
        
        auto condition = parseExpression();
        if (!condition) {
            return nullptr;
        }
        
        if (!expect(TokenType::DO)) {
            return nullptr;
        }
        
        auto body = parseStatementList();
        
        if (!expect(TokenType::END)) {
            return nullptr;
        }
        
        if (currentToken()->type == TokenType::SEMICOLON) {
            advance();
        }
        
        return upcast_shared_ptr<WhileStatement, ASTNode>(std::make_shared<WhileStatement>(condition, body, lineNo));
    }

    ASTNodePtr Parser::parseExpression() {
        auto left = parseSimpleExpression();
        if (!left) {
            return nullptr;
        }
        
        TokenType type = currentToken()->type;
        if (type == TokenType::EQ || type == TokenType::LT || type == TokenType::GT ||
            type == TokenType::LE || type == TokenType::GE || type == TokenType::NE) {
            String op = currentToken()->value;
            advance();
            auto right = parseSimpleExpression();
            if (!right) {
                return nullptr;
            }
            return upcast_shared_ptr<BinaryOp, ASTNode>(std::make_shared<BinaryOp>(op, left, right));
        }
        
        return left;
    }

    ASTNodePtr Parser::parseSimpleExpression() {
        auto left = parseTerm();
        if (!left) {
            return nullptr;
        }
        
        while (currentToken()->type == TokenType::PLUS || currentToken()->type == TokenType::MINUS) {
            String op = currentToken()->value;
            advance();
            auto right = parseTerm();
            if (!right) {
                return nullptr;
            }
            left = upcast_shared_ptr<BinaryOp, ASTNode>(std::make_shared<BinaryOp>(op, left, right));
        }
        
        return left;
    }

    ASTNodePtr Parser::parseTerm() {
        auto left = parseFactor();
        if (!left) {
            return nullptr;
        }
        
        while (currentToken()->type == TokenType::MUL || 
               currentToken()->type == TokenType::DIV ||
               currentToken()->type == TokenType::MOD) {
            String op = currentToken()->value;
            advance();
            auto right = parseFactor();
            if (!right) {
                return nullptr;
            }
            left = upcast_shared_ptr<BinaryOp, ASTNode>(std::make_shared<BinaryOp>(op, left, right));
        }
        
        return left;
    }

    ASTNodePtr Parser::parseFactor() {
        TokenPtr token = currentToken();
        
        if (token->type == TokenType::LPAREN) {
            advance();
            auto expr = parseExpression();
            if (!expr) {
                return nullptr;
            }
            if (!expect(TokenType::RPAREN)) {
                return nullptr;
            }
            return expr;
        } else if (token->type == TokenType::NUMBER) {
            int value = std::stoi(token->value);
            int lineNo = token->line;
            advance();
            return upcast_shared_ptr<Number, ASTNode>(std::make_shared<Number>(value, lineNo));
        } else if (token->type == TokenType::ID) {
            String name = token->value;
            int lineNo = token->line;
            advance();
            return upcast_shared_ptr<Identifier, ASTNode>(std::make_shared<Identifier>(name, lineNo));
        } else if (token->type == TokenType::MINUS) {
            int lineNo = token->line;
            advance();
            auto operand = parseFactor();
            if (!operand) {
                return nullptr;
            }
            return upcast_shared_ptr<UnaryOp, ASTNode>(std::make_shared<UnaryOp>("-", operand, lineNo));
        } else {
            addError("Unexpected token in factor");
            return nullptr;
        }
    }
}
