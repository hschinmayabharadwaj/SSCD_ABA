// Virtual machine implementation
#include "../include/virtual_machine.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace tiny {
    VirtualMachine::VirtualMachine()
        : pc(0), inputPtr(0), traceEnabled(false) {}

    void VirtualMachine::setInput(const std::vector<int>& values) {
        inputBuffer = values;
        inputPtr = 0;
    }

    bool VirtualMachine::execute(const InstructionVec& code) {
        stack.clear();
        memory.clear();
        pc = 0;
        inputPtr = 0;
        outputBuffer.clear();
        executionTrace.clear();

        // Build label map
        std::map<String, size_t> labelMap;
        for (size_t i = 0; i < code.size(); ++i) {
            if (!code[i]->label.empty()) {
                labelMap[code[i]->label] = i;
            }
        }

        // Execute instructions
        try {
            while (pc < code.size()) {
                const auto& instr = code[pc];
                
                if (instr->op == OpCode::HALT) {
                    break;
                }
                
                executeInstruction(instr.get(), labelMap);
                pc++;
            }
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Runtime error: " << e.what() << std::endl;
            return false;
        }
    }

    void VirtualMachine::executeInstruction(const Instruction* instr, const std::map<String, size_t>& labelMap) {
        if (traceEnabled) {
            std::stringstream ss;
            ss << "PC=" << pc << ": " << instr->toString();
            executionTrace.push_back(ss.str());
        }

        auto pop = [this]() {
            if (stack.empty()) throw std::runtime_error("Stack underflow");
            int val = stack.back();
            stack.pop_back();
            return val;
        };

        auto push = [this](int val) {
            stack.push_back(val);
        };

        switch (instr->op) {
            case OpCode::LOAD_CONST: {
                int value = std::stoi(instr->arg);
                push(value);
                break;
            }
            case OpCode::LOAD_VAR: {
                if (memory.find(instr->arg) == memory.end()) {
                    throw std::runtime_error("Variable '" + instr->arg + "' not initialized");
                }
                push(memory[instr->arg]);
                break;
            }
            case OpCode::STORE_VAR: {
                int value = pop();
                memory[instr->arg] = value;
                break;
            }
            case OpCode::ADD: {
                int b = pop(), a = pop();
                push(a + b);
                break;
            }
            case OpCode::SUB: {
                int b = pop(), a = pop();
                push(a - b);
                break;
            }
            case OpCode::MUL: {
                int b = pop(), a = pop();
                push(a * b);
                break;
            }
            case OpCode::DIV: {
                int b = pop(), a = pop();
                if (b == 0) throw std::runtime_error("Division by zero");
                push(a / b);
                break;
            }
            case OpCode::MOD: {
                int b = pop(), a = pop();
                if (b == 0) throw std::runtime_error("Modulo by zero");
                push(a % b);
                break;
            }
            case OpCode::EQ: {
                int b = pop(), a = pop();
                push(a == b ? 1 : 0);
                break;
            }
            case OpCode::LT: {
                int b = pop(), a = pop();
                push(a < b ? 1 : 0);
                break;
            }
            case OpCode::GT: {
                int b = pop(), a = pop();
                push(a > b ? 1 : 0);
                break;
            }
            case OpCode::LE: {
                int b = pop(), a = pop();
                push(a <= b ? 1 : 0);
                break;
            }
            case OpCode::GE: {
                int b = pop(), a = pop();
                push(a >= b ? 1 : 0);
                break;
            }
            case OpCode::NE: {
                int b = pop(), a = pop();
                push(a != b ? 1 : 0);
                break;
            }
            case OpCode::NOT: {
                int a = pop();
                push(a ? 0 : 1);
                break;
            }
            case OpCode::AND: {
                int b = pop(), a = pop();
                push((a && b) ? 1 : 0);
                break;
            }
            case OpCode::OR: {
                int b = pop(), a = pop();
                push((a || b) ? 1 : 0);
                break;
            }
            case OpCode::JMP: {
                auto it = labelMap.find(instr->arg);
                if (it != labelMap.end()) {
                    pc = it->second - 1; // -1 because pc will be incremented
                } else {
                    // Try to parse as numeric address
                    try {
                        pc = std::stoi(instr->arg) - 1;
                    } catch (...) {
                        // Ignore invalid jump
                    }
                }
                break;
            }
            case OpCode::JMP_FALSE: {
                int val = pop();
                if (!val) {
                    auto it = labelMap.find(instr->arg);
                    if (it != labelMap.end()) {
                        pc = it->second - 1;
                    } else {
                        // Try to parse as numeric address
                        try {
                            pc = std::stoi(instr->arg) - 1;
                        } catch (...) {
                            // Ignore invalid jump
                        }
                    }
                }
                break;
            }
            case OpCode::JMP_TRUE: {
                int val = pop();
                if (val) {
                    auto it = labelMap.find(instr->arg);
                    if (it != labelMap.end()) {
                        pc = it->second - 1;
                    } else {
                        // Try to parse as numeric address
                        try {
                            pc = std::stoi(instr->arg) - 1;
                        } catch (...) {
                            // Ignore invalid jump
                        }
                    }
                }
                break;
            }
            case OpCode::READ: {
                if (inputPtr >= inputBuffer.size()) {
                    throw std::runtime_error("Input buffer exhausted");
                }
                push(inputBuffer[inputPtr++]);
                break;
            }
            case OpCode::WRITE: {
                int val = pop();
                outputBuffer.push_back(val);
                break;
            }
            default:
                throw std::runtime_error("Unknown instruction");
        }
    }

    String VirtualMachine::getMemoryString() const {
        std::stringstream ss;
        ss << "Memory State:\n";
        ss << "============================================================\n";
        
        if (memory.empty()) {
            ss << "  (empty)\n";
        } else {
            for (const auto& pair : memory) {
                ss << "  " << std::left << std::setw(20) << pair.first;
                ss << " = " << pair.second << "\n";
            }
        }
        
        return ss.str();
    }

    String VirtualMachine::getOutputString() const {
        std::stringstream ss;
        ss << "Output:\n";
        ss << "============================================================\n";
        
        if (outputBuffer.empty()) {
            ss << "  (empty)\n";
        } else {
            ss << "  ";
            for (int i = 0; i < outputBuffer.size(); ++i) {
                if (i > 0) ss << " ";
                ss << outputBuffer[i];
            }
            ss << "\n";
        }
        
        return ss.str();
    }

    String VirtualMachine::getTraceString() const {
        std::stringstream ss;
        ss << "Execution Trace:\n";
        ss << "============================================================\n";
        
        for (size_t i = 0; i < executionTrace.size(); ++i) {
            ss << std::setw(3) << (i + 1) << ": " << executionTrace[i] << "\n";
        }
        
        return ss.str();
    }
}
