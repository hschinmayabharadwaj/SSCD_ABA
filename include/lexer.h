// Lexical analyzer for TINY language
#pragma once

#include "common.h"
#include "token.h"
#include <map>

namespace tiny {
    class Lexer {
    private:
        String source;
        size_t pos;
        int line;
        int col;
        TokenVector tokens;
        Strings errorList;

        static const std::map<String, TokenType> keywords;

        char peek(size_t offset = 0);
        char advance();
        void skipWhitespace();
        TokenPtr readNumber();
        TokenPtr readIdentifier();

    public:
        Lexer(const String& source);
        TokenVector tokenize();
        const Strings& getErrors() const { return errorList; }
        void addError(const String& message) { errorList.push_back(message); }
    };
}
