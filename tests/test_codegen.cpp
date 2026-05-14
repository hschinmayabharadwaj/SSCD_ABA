// Comprehensive tests for TINY code generator
#include <iostream>
#include <cassert>
#include <memory>
#include "include/tiny_compiler.h"

using namespace tiny;

// Test utilities
class TestRunner {
private:
    int passed = 0;
    int failed = 0;
    String currentTest;

public:
    void startTest(const String& name) {
        currentTest = name;
    }

    void assertTrue(bool condition, const String& message) {
        if (condition) {
            std::cout << "✓ " << currentTest << ": " << message << "\n";
            passed++;
        } else {
            std::cout << "✗ " << currentTest << ": " << message << "\n";
            failed++;
        }
    }

    void assertEqual(int actual, int expected, const String& message) {
        if (actual == expected) {
            std::cout << "✓ " << currentTest << ": " << message << " (got " << expected << ")\n";
            passed++;
        } else {
            std::cout << "✗ " << currentTest << ": " << message << " (expected " << expected << ", got " << actual << ")\n";
            failed++;
        }
    }

    void printSummary() {
        std::cout << "\n=== TEST SUMMARY ===\n";
        std::cout << "Passed: " << passed << "\n";
        std::cout << "Failed: " << failed << "\n";
        std::cout << "Total:  " << (passed + failed) << "\n";
    }

    int getFailedCount() const { return failed; }
};

TestRunner testRunner;

// Test 1: Simple assignment
void testSimpleAssignment() {
    testRunner.startTest("Simple Assignment");
    
    TinyCompiler compiler;
    String code = "x := 42;";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(output.empty(), "No output generated");
}

// Test 2: Arithmetic operations
void testArithmetic() {
    testRunner.startTest("Arithmetic Operations");
    
    TinyCompiler compiler;
    String code = "x := 10 + 5; y := x * 2; z := y - 7; write z;";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 23, "Arithmetic result correct");
    }
}

// Test 3: Read and write
void testReadWrite() {
    testRunner.startTest("Read and Write");
    
    TinyCompiler compiler;
    String code = "read x; write x;";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({42});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 42, "Read/write preserved value");
    }
}

// Test 4: If statement
void testIfStatement() {
    testRunner.startTest("If Statement");
    
    TinyCompiler compiler;
    String code = "x := 10; if x > 5 then write 1; else write 0; end;";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 1, "If condition evaluated correctly");
    }
}

// Test 5: While loop
void testWhileLoop() {
    testRunner.startTest("While Loop");
    
    TinyCompiler compiler;
    String code = R"(
        x := 1;
        sum := 0;
        while x <= 5 do
            sum := sum + x;
            x := x + 1;
        end;
        write sum;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 15, "Sum calculation correct (1+2+3+4+5=15)");
    }
}

// Test 6: Factorial
void testFactorial() {
    testRunner.startTest("Factorial Computation");
    
    TinyCompiler compiler;
    String code = R"(
        read n;
        result := 1;
        while n > 1 do
            result := result * n;
            n := n - 1;
        end;
        write result;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({5});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 120, "Factorial(5) = 120");
    }
}

// Test 7: Fibonacci
void testFibonacci() {
    testRunner.startTest("Fibonacci Computation");
    
    TinyCompiler compiler;
    String code = R"(
        read n;
        a := 0;
        b := 1;
        i := 0;
        while i < n do
            temp := a + b;
            a := b;
            b := temp;
            i := i + 1;
        end;
        write a;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({7});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(!output.empty(), "Output was generated");
    if (!output.empty()) {
        testRunner.assertEqual(output[0], 13, "Fibonacci(7) = 13");
    }
}

// Test 8: Comparison operators
void testComparisons() {
    testRunner.startTest("Comparison Operators");
    
    TinyCompiler compiler;
    String code = R"(
        x := 10;
        if x = 10 then write 1; end;
        if x < 20 then write 2; end;
        if x > 5 then write 3; end;
        if x <= 10 then write 4; end;
        if x >= 10 then write 5; end;
        if x != 5 then write 6; end;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(output.size() == 6, "All comparisons generated output");
}

// Test 9: Multiple reads and writes
void testMultipleIO() {
    testRunner.startTest("Multiple Read/Write Operations");
    
    TinyCompiler compiler;
    String code = R"(
        read a;
        read b;
        read c;
        write a;
        write b;
        write c;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({1, 2, 3});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(output.size() == 3, "Correct number of outputs");
    if (output.size() == 3) {
        testRunner.assertEqual(output[0], 1, "First output");
        testRunner.assertEqual(output[1], 2, "Second output");
        testRunner.assertEqual(output[2], 3, "Third output");
    }
}

// Test 10: Modulo and division
void testModuloAndDivision() {
    testRunner.startTest("Modulo and Division");
    
    TinyCompiler compiler;
    String code = R"(
        x := 17;
        y := 5;
        write x / y;
        write x % y;
    )";
    
    bool compiled = compiler.compile(code);
    testRunner.assertTrue(compiled, "Code compiled successfully");
    
    bool ran = compiler.run({});
    testRunner.assertTrue(ran, "Code executed successfully");
    
    auto output = compiler.getVM().getOutput();
    testRunner.assertTrue(output.size() == 2, "Both operations executed");
    if (output.size() == 2) {
        testRunner.assertEqual(output[0], 3, "Division: 17/5 = 3");
        testRunner.assertEqual(output[1], 2, "Modulo: 17%5 = 2");
    }
}

int main() {
    std::cout << "=== TINY COMPILER C++ TEST SUITE ===\n\n";
    
    testSimpleAssignment();
    testArithmetic();
    testReadWrite();
    testIfStatement();
    testWhileLoop();
    testFactorial();
    testFibonacci();
    testComparisons();
    testMultipleIO();
    testModuloAndDivision();
    
    testRunner.printSummary();
    
    return testRunner.getFailedCount();
}
