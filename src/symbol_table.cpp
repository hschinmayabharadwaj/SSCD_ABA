// Symbol table implementation
#include "../include/symbol_table.h"
#include <sstream>
#include <iomanip>

namespace tiny {
    bool SymbolTable::insert(const String& name, SymbolType type) {
        if (symbols.find(name) != symbols.end()) {
            addError("Symbol '" + name + "' already declared");
            return false;
        }
        symbols[name] = SymbolInfo(name, type);
        return true;
    }

    SymbolInfo* SymbolTable::lookup(const String& name) {
        auto it = symbols.find(name);
        if (it != symbols.end()) {
            return &it->second;
        }
        return nullptr;
    }

    bool SymbolTable::declare(const String& name, int lineNo) {
        if (symbols.find(name) != symbols.end()) {
            addError("Variable '" + name + "' already declared");
            return false;
        }
        
        SymbolInfo info(name, SymbolType::INTEGER);
        info.lineDeclared = lineNo;
        symbols[name] = info;
        return true;
    }

    bool SymbolTable::declareUsed(const String& name, int lineNo) {
        auto it = symbols.find(name);
        if (it == symbols.end()) {
            // Implicit declaration
            SymbolInfo info(name, SymbolType::INTEGER);
            info.lineDeclared = lineNo;
            symbols[name] = info;
        }
        return true;
    }

    String SymbolTable::toString() const {
        std::stringstream ss;
        ss << "Symbol Table:\n";
        ss << "============================================================\n";
        
        if (symbols.empty()) {
            ss << "  (empty)\n";
        } else {
            ss << "Name                 Type            Line      \n";
            ss << "------------------------------------------------------------\n";
            for (const auto& pair : symbols) {
                const auto& info = pair.second;
                ss << std::left << std::setw(20) << info.name;
                ss << std::left << std::setw(15) << "integer";
                ss << std::left << std::setw(10) << info.lineDeclared << "\n";
            }
        }
        
        return ss.str();
    }
}
