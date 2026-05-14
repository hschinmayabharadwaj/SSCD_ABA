// Instruction implementation
#include "../include/instruction.h"

namespace tiny {
    String Instruction::toString() const {
        std::stringstream ss;
        
        if (!label.empty()) {
            ss << label << ": ";
        } else {
            ss << "    ";
        }
        
        ss << opCodeToString(op);
        if (!arg.empty()) {
            ss << " " << arg;
        }
        
        return ss.str();
    }
}
