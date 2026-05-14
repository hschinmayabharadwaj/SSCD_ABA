// Tiny compiler implementation
#include "../include/tiny_compiler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

namespace tiny {
    TinyCompiler::TinyCompiler() {}

    bool TinyCompiler::compile(const String& source) {
        this->source = source;
        
        // Phase 1: Lexical Analysis
        Lexer lexer(source);
        tokens = lexer.tokenize();
        
        if (!lexer.getErrors().empty()) {
            std::cerr << "Lexical Analysis Errors:\n";
            for (const auto& err : lexer.getErrors()) {
                std::cerr << "  " << err << "\n";
            }
            return false;
        }
        
        // Phase 2: Syntax Analysis
        Parser parser(tokens);
        ast = parser.parse();
        
        if (!parser.getErrors().empty()) {
            std::cerr << "Syntax Analysis Errors:\n";
            for (const auto& err : parser.getErrors()) {
                std::cerr << "  " << err << "\n";
            }
            return false;
        }
        
        if (!ast) {
            std::cerr << "Parse failed: No AST generated\n";
            return false;
        }
        
        // Phase 3: Code Generation
        CodeGenerator codegen;
        code = codegen.generate(ast.get());
        
        if (codegen.hasErrors()) {
            std::cerr << "Code Generation Errors:\n";
            for (const auto& err : codegen.getErrors()) {
                std::cerr << "  " << err << "\n";
            }
            return false;
        }
        
        return true;
    }

    bool TinyCompiler::compileFile(const String& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Cannot open file: " << filename << "\n";
            return false;
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        return compile(buffer.str());
    }

    bool TinyCompiler::run(const std::vector<int>& inputs) {
        if (code.empty()) {
            std::cerr << "No code to execute. Compile first.\n";
            return false;
        }
        
        vm.setInput(inputs);
        return vm.execute(code);
    }

    String TinyCompiler::getTokensString() const {
        std::stringstream ss;
        ss << "Tokens:\n";
        ss << "============================================================\n";
        
        for (size_t i = 0; i < tokens.size(); ++i) {
            ss << std::left << std::setw(3) << i << ": " << tokens[i]->toString() << "\n";
        }
        
        return ss.str();
    }

    String TinyCompiler::getCodeString() const {
        std::stringstream ss;
        ss << "Generated Code:\n";
        ss << "============================================================\n";
        
        for (size_t i = 0; i < code.size(); ++i) {
            std::stringstream index;
            index << i << ":";
            ss << std::left << std::setw(5) << index.str() << " " << code[i]->toString() << "\n";
        }
        
        return ss.str();
    }

    String TinyCompiler::getOutputString() const {
        return vm.getOutputString();
    }

    String TinyCompiler::getFullReport() const {
        std::stringstream ss;
        ss << "=== TINY COMPILER REPORT ===\n\n";
        ss << getTokensString() << "\n";
        ss << getCodeString() << "\n";
        ss << vm.getMemoryString() << "\n";
        ss << vm.getOutputString();
        return ss.str();
    }
}
