// Virtual machine for executing TINY code
#pragma once

#include "common.h"
#include "instruction.h"
#include <vector>
#include <map>
#include <stack>

namespace tiny {
    class VirtualMachine {
    private:
        std::vector<int> stack;
        std::map<String, int> memory;
        size_t pc;
        std::vector<int> inputBuffer;
        size_t inputPtr;
        std::vector<int> outputBuffer;
        bool traceEnabled;
        Strings executionTrace;

        void executeInstruction(const Instruction* instr, const std::map<String, size_t>& labelMap);

    public:
        VirtualMachine();
        
        bool execute(const InstructionVec& code);
        void setInput(const std::vector<int>& values);
        std::vector<int> getOutput() const { return outputBuffer; }
        std::map<String, int> getMemoryState() const { return memory; }
        
        void enableTrace(bool enabled = true) { traceEnabled = enabled; }
        const Strings& getTrace() const { return executionTrace; }
        
        String getMemoryString() const;
        String getOutputString() const;
        String getTraceString() const;
    };
}
