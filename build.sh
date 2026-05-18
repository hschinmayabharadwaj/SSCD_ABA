#!/bin/bash

# Build script for TINY Compiler with Lex/Yacc support

set -e

echo "=========================================="
echo "TINY Compiler Build Script (Lex/Yacc)"
echo "=========================================="
echo ""

# Check for required tools
echo "[1/5] Checking for required tools..."

if ! command -v cmake &> /dev/null; then
    echo "❌ CMake not found. Please install CMake."
    exit 1
fi
echo "✓ CMake found: $(cmake --version | head -1)"

if ! command -v flex &> /dev/null; then
    echo "❌ Flex not found. Please install Flex."
    echo ""
    echo "Installation:"
    echo "  macOS:  brew install flex"
    echo "  Ubuntu: sudo apt-get install flex"
    echo "  Fedora: sudo dnf install flex"
    exit 1
fi
echo "✓ Flex found: $(flex --version)"

if ! command -v bison &> /dev/null; then
    echo "❌ Bison not found. Please install Bison."
    echo ""
    echo "Installation:"
    echo "  macOS:  brew install bison"
    echo "  Ubuntu: sudo apt-get install bison"
    echo "  Fedora: sudo dnf install bison"
    exit 1
fi
echo "✓ Bison found: $(bison --version | head -1)"

if ! command -v make &> /dev/null; then
    echo "❌ Make not found. Please install Make."
    exit 1
fi
echo "✓ Make found"

echo ""
echo "[2/5] Creating build directory..."
if [ -d "build" ]; then
    echo "Build directory exists. Using existing directory."
else
    mkdir build
    echo "✓ Created build directory"
fi

echo ""
echo "[3/5] Running CMake..."
cd build
cmake ..
echo "✓ CMake configuration complete"

echo ""
echo "[4/5] Building TINY Compiler..."
make -j$(nproc 2>/dev/null || echo 1)
echo "✓ Build complete"

echo ""
echo "[5/5] Running tests..."
if [ -f "tests/test-codegen" ]; then
    make test
    echo "✓ Tests passed"
else
    echo "⚠ Test executable not found. Skipping tests."
fi

echo ""
echo "=========================================="
echo "Build successful! ✓"
echo "=========================================="
echo ""
echo "Usage:"
echo "  ./tiny-compiler ../examples/factorial.tiny -i 5"
echo "  ./tiny-compiler ../examples/fibonacci.tiny -c"
echo ""
