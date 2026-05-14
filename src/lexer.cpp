// Lexer implementation
#include "../include/lexer.h"
#include <cctype>
#include <sstream>

namespace tiny {
    const std::map<String, TokenType> Lexer::keywords = {
        {"READ", TokenType::READ},
        {"WRITE", TokenType::WRITE},
        {"IF", TokenType::IF},
        {"THEN", TokenType::THEN},
        {"ELSE", TokenType::ELSE},
        {"END", TokenType::END},
        {"WHILE", TokenType::WHILE},
        {"DO", TokenType::DO}
    };

    Lexer::Lexer(const String& source)
        : source(source), pos(0), line(1), col(1) {}

    char Lexer::peek(size_t offset) {
        if (pos + offset < source.length()) {
            return source[pos + offset];
        }
        return '\0';
    }

    char Lexer::advance() {
        if (pos < source.length()) {
            char ch = source[pos++];
            if (ch == '\n') {
                line++;
                col = 1;
            } else {
                col++;
            }
            return ch;
        }
        return '\0';
    }

    void Lexer::skipWhitespace() {
        while (peek()) {
            if (std::isspace(peek())) {
                advance();
            } else if (peek() == '{') {
                // Skip comment
                while (peek() && peek() != '}') {
                    advance();
                }
                if (peek() == '}') {
                    advance();
                }
            } else {
                break;
            }
        }
    }

    TokenPtr Lexer::readNumber() {
        int startLine = line;
        int startCol = col;
        String numStr;
        
        while (peek() && std::isdigit(peek())) {
            numStr += advance();
        }
        
        return std::make_shared<Token>(TokenType::NUMBER, numStr, startLine, startCol);
    }

    TokenPtr Lexer::readIdentifier() {
        int startLine = line;
        int startCol = col;
        String idStr;
        
        while (peek() && (std::isalnum(peek()) || peek() == '_')) {
            idStr += advance();
        }
        
        // Convert to uppercase for keyword matching
        String upper = idStr;
        std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
        
        auto it = keywords.find(upper);
        TokenType type = (it != keywords.end()) ? it->second : TokenType::ID;
        
        return std::make_shared<Token>(type, idStr, startLine, startCol);
    }

    TokenVector Lexer::tokenize() {
        tokens.clear();
        errorList.clear();
        
        while (pos < source.length()) {
            skipWhitespace();
            
            if (pos >= source.length()) {
                break;
            }
            
            int startLine = line;
            int startCol = col;
            char ch = peek();
            
            if (std::isdigit(ch)) {
                tokens.push_back(readNumber());
            } else if (std::isalpha(ch) || ch == '_') {
                tokens.push_back(readIdentifier());
            } else if (ch == ':') {
                advance();
                if (peek() == '=') {
                    advance();
                    tokens.push_back(std::make_shared<Token>(TokenType::ASSIGN, ":=", startLine, startCol));
                } else {
                    addError("Expected '=' after ':'");
                }
            } else if (ch == '+') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::PLUS, "+", startLine, startCol));
            } else if (ch == '-') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::MINUS, "-", startLine, startCol));
            } else if (ch == '*') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::MUL, "*", startLine, startCol));
            } else if (ch == '/') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::DIV, "/", startLine, startCol));
            } else if (ch == '%') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::MOD, "%", startLine, startCol));
            } else if (ch == '=') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::EQ, "=", startLine, startCol));
            } else if (ch == '<') {
                advance();
                if (peek() == '=') {
                    advance();
                    tokens.push_back(std::make_shared<Token>(TokenType::LE, "<=", startLine, startCol));
                } else {
                    tokens.push_back(std::make_shared<Token>(TokenType::LT, "<", startLine, startCol));
                }
            } else if (ch == '>') {
                advance();
                if (peek() == '=') {
                    advance();
                    tokens.push_back(std::make_shared<Token>(TokenType::GE, ">=", startLine, startCol));
                } else {
                    tokens.push_back(std::make_shared<Token>(TokenType::GT, ">", startLine, startCol));
                }
            } else if (ch == '!') {
                advance();
                if (peek() == '=') {
                    advance();
                    tokens.push_back(std::make_shared<Token>(TokenType::NE, "!=", startLine, startCol));
                } else {
                    addError("Expected '=' after '!'");
                }
            } else if (ch == '(') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::LPAREN, "(", startLine, startCol));
            } else if (ch == ')') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::RPAREN, ")", startLine, startCol));
            } else if (ch == ';') {
                advance();
                tokens.push_back(std::make_shared<Token>(TokenType::SEMICOLON, ";", startLine, startCol));
            } else {
                std::stringstream ss;
                ss << "Unexpected character: " << ch;
                addError(ss.str());
                advance();
            }
        }
        
        tokens.push_back(std::make_shared<Token>(TokenType::EOF_TOKEN, "", line, col));
        return tokens;
    }
}
