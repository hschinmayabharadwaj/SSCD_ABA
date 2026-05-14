// Parser for TINY language
#pragma once

#include "common.h"
#include "token.h"
#include "ast_nodes.h"
#include <memory>

namespace tiny {
    class Parser {
    private:
        TokenVector tokens;
        size_t pos;
        Strings errorList;

        TokenPtr currentToken();
        TokenPtr peekToken(size_t offset = 0);
        TokenPtr advance();
        bool expect(TokenType type);
        void addError(const String& message);

        // Parsing methods
        std::shared_ptr<Program> parseProgram();
        std::vector<ASTNodePtr> parseStatementList();
        ASTNodePtr parseStatement();
        ASTNodePtr parseAssignmentStatement();
        ASTNodePtr parseReadStatement();
        ASTNodePtr parseWriteStatement();
        ASTNodePtr parseIfStatement();
        ASTNodePtr parseWhileStatement();
        ASTNodePtr parseExpression();
        ASTNodePtr parseSimpleExpression();
        ASTNodePtr parseTerm();
        ASTNodePtr parseFactor();

    public:
        Parser(const TokenVector& tokens);
        std::shared_ptr<Program> parse();
        const Strings& getErrors() const { return errorList; }
    };
}
