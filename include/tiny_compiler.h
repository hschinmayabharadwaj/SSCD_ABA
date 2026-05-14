// Main compiler orchestrator for TINY language
#pragma once

#include "common.h"
#include "lexer.h"
#include "parser.h"
#include "code_generator.h"
#include "virtual_machine.h"
#include <memory>

namespace tiny {
    class TinyCompiler {
    private:
        String source;
        TokenVector tokens;
        std::shared_ptr<ASTNode> ast;
        InstructionVec code;
        VirtualMachine vm;

    public:
        TinyCompiler();
        
        bool compile(const String& source);
        bool compileFile(const String& filename);
        bool run(const std::vector<int>& inputs = {});
        
        // Getters
        const TokenVector& getTokens() const { return tokens; }
        std::shared_ptr<ASTNode> getAST() const { return ast; }
        const InstructionVec& getCode() const { return code; }
        VirtualMachine& getVM() { return vm; }
        const VirtualMachine& getVM() const { return vm; }
        
        // Output methods
        String getTokensString() const;
        String getCodeString() const;
        String getOutputString() const;
        String getFullReport() const;
    };
}
