// Main driver for TINY language compiler
#include "include/tiny_compiler.h"
#include <iostream>
#include <sstream>

using namespace tiny;

void printUsage(const String& progName) {
    std::cout << "Usage: " << progName << " [options] <file.tiny>\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help          Show this help message\n";
    std::cout << "  -t, --tokens        Show tokens\n";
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
    bool showTokens = false;
    bool showCode = false;
    bool showReport = false;

    // Parse arguments
    for (int i = 1; i < argc; ++i) {
        String arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-t" || arg == "--tokens") {
            showTokens = true;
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

    // Compile and run
    TinyCompiler compiler;
    
    std::cout << "Compiling " << filename << "...\n";
    if (!compiler.compileFile(filename)) {
        std::cerr << "Compilation failed\n";
        return 1;
    }
    
    std::cout << "Compilation successful!\n\n";
    
    if (showTokens) {
        std::cout << compiler.getTokensString() << "\n";
    }
    
    if (showCode) {
        std::cout << compiler.getCodeString() << "\n";
    }
    
    if (!inputs.empty()) {
        std::cout << "Running with inputs: ";
        for (size_t i = 0; i < inputs.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << inputs[i];
        }
        std::cout << "\n";
    }
    
    if (!compiler.run(inputs)) {
        std::cerr << "Execution failed\n";
        return 1;
    }
    
    std::cout << "\nExecution successful!\n";
    std::cout << compiler.getOutputString() << "\n";
    
    if (showReport) {
        std::cout << compiler.getFullReport() << "\n";
    }
    
    return 0;
}
