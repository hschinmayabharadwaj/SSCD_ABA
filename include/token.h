// Token representation
#pragma once

#include "common.h"

namespace tiny {
    class Token {
    public:
        TokenType type;
        String value;
        int line;
        int col;

        Token(TokenType type, const String& value, int line, int col)
            : type(type), value(value), line(line), col(col) {}

        String toString() const {
            std::stringstream ss;
            ss << "Token(" << static_cast<int>(type) << ", '" << value << "', " << line << ":" << col << ")";
            return ss.str();
        }
    };

    using TokenPtr = Shared<Token>;
    using TokenVector = std::vector<TokenPtr>;
}
