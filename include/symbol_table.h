// Symbol table for TINY language
#pragma once

#include "common.h"
#include <map>

namespace tiny {
    struct SymbolInfo {
        String name;
        SymbolType type;
        int scope;
        int lineDeclared;
        String location;

        SymbolInfo() : name(""), type(SymbolType::INTEGER), scope(0), lineDeclared(0), location("") {}
        
        SymbolInfo(const String& name, SymbolType type, int scope = 0)
            : name(name), type(type), scope(scope), lineDeclared(0), location("") {}
    };

    class SymbolTable {
    private:
        std::map<String, SymbolInfo> symbols;
        Strings errorList;

    public:
        SymbolTable() = default;

        bool insert(const String& name, SymbolType type);
        SymbolInfo* lookup(const String& name);
        bool declare(const String& name, int lineNo = 0);
        bool declareUsed(const String& name, int lineNo = 0);
        std::map<String, SymbolInfo>& getSymbols() { return symbols; }
        
        void addError(const String& message) { errorList.push_back(message); }
        const Strings& getErrors() const { return errorList; }
        bool hasErrors() const { return !errorList.empty(); }
        
        String toString() const;
    };
}
