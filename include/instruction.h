// Instructions for the virtual machine
#pragma once

#include "common.h"

namespace tiny {
    class Instruction {
    public:
        OpCode op;
        String arg;
        String label;

        Instruction(OpCode op, const String& arg = "", const String& label = "")
            : op(op), arg(arg), label(label) {}

        String toString() const;
    };

    using InstructionPtr = std::unique_ptr<Instruction>;
    using InstructionVec = std::vector<InstructionPtr>;
}
