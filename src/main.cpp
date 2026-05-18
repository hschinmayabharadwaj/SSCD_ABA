// Main driver for TINY language compiler with Lex/Yacc
#include "include/tiny_compiler.h"
#include "include/code_generator.h"
#include "include/virtual_machine.h"
#include <iostream>
#include <sstream>
#include <fstream>

using namespace tiny;

// Forward declaration of Yacc parser function
std::shared_ptr<tiny::Program> parse_file(const char* filename);

void printUsage(const String& progName) {
    std::cout << "Usage: " << progName << " [options] <file.tiny>\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help          Show this help message\n";
    std::cout << "  -c, --code          Show generated code\n";
    std::cout << "  -r, --report        Show full report\n";
    std::cout << "  -i <inputs>         Provide comma-separated inputs\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    String filename;
    std::vector<int> inputs;
    bool showCode = false;
    bool showReport = false;

    // Parse arguments
    for (int i = 1; i < argc; ++i) {
        String arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-c" || arg == "--code") {
            showCode = true;
        } else if (arg == "-r" || arg == "--report") {
            showReport = true;
        } else if (arg == "-i" || arg == "--input") {
            if (i + 1 < argc) {
                String inputStr = argv[++i];
                std::stringstream ss(inputStr);
                String token;
                while (std::getline(ss, token, ',')) {
                    inputs.push_back(std::stoi(token));
                }
            }
        } else if (arg[0] != '-') {
            filename = arg;
        }
    }

    if (filename.empty()) {
        std::cerr << "Error: No input file specified\n";
        printUsage(argv[0]);
        return 1;
    }

    // Parse the file using Lex/Yacc
    std::cout << "Parsing " << filename << " (using Lex/Yacc)...\n";
    auto program = parse_file(filename.c_str());
    
    if (!program) {
        std::cerr << "Parse error\n";
        return 1;
    }
    
    std::cout << "Parse successful!\n\n";
    
    // Generate code using visitor pattern
    CodeGenerator codegen;
    program->accept(&codegen);
    codegen.emit(OpCode::HALT);  // Add halt instruction
    const auto& code = codegen.getCode();
    
    if (showCode) {
        std::cout << "Generated Code:\n";
        for (size_t i = 0; i < code.size(); ++i) {
            std::cout << i << ": " << code[i]->toString() << "\n";
        }
        std::cout << "\n";
    }
    
    // Create and run virtual machine
    VirtualMachine vm;
    vm.setInput(inputs);
    
    if (!inputs.empty()) {
        std::cout << "Running with inputs: ";
        for (size_t i = 0; i < inputs.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << inputs[i];
        }
        std::cout << "\n";
    }
    
    if (!vm.execute(code)) {
        std::cerr << "Execution failed\n";
        return 1;
    }
    
    std::cout << "\nExecution successful!\n";
    std::cout << "Output:\n";
    for (int val : vm.getOutput()) {
        std::cout << val << "\n";
    }
    
    if (showReport) {
        std::cout << "\nMemory State:\n";
        auto memory = vm.getMemoryState();
        for (const auto& [var, val] : memory) {
            std::cout << "  " << var << " = " << val << "\n";
        }
    }
    
    return 0;
}
