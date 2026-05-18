# Build Instructions for TINY Compiler (C++ with Lex/Yacc)

## Overview

This project uses **Lex** (Flex) and **Yacc** (Bison) for lexical and syntactic analysis. These are industry-standard compiler construction tools that generate the tokenizer and parser from declarative specifications.

## Platform-Specific Setup

### macOS

#### Prerequisites
```bash
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install required tools
brew install cmake
brew install flex bison
brew install llvm  # Or use Apple Clang
```

#### Build
```bash
cd /Users/chinmayabharadwajhs/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/usr/local/opt/flex:/usr/local/opt/bison ..
make
make test
```

#### Verify Installation
```bash
flex --version
bison --version
```

### Linux (Ubuntu/Debian)

#### Prerequisites
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git flex bison
```

#### Build
```bash
cd ~/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake ..
make
make test
```

#### Verify Installation
```bash
flex --version
bison --version
```

### Linux (Fedora/RHEL)

#### Prerequisites
```bash
sudo dnf install gcc-c++ cmake make git flex bison
```

#### Build
```bash
cd ~/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake ..
make
make test
```

### Windows (MinGW with MSYS2)

#### Prerequisites
- Install MSYS2 from https://www.msys2.org/
- Open MSYS2 terminal and run:
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake flex bison
```

#### Build
```bash
cd /c/Users/YourUsername/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake -G "Unix Makefiles" ..
make
make test
```

### Windows (Visual Studio with MSYS2)

#### Prerequisites
- Install Visual Studio 2019 or 2022 with C++ workload
- Install CMake from https://cmake.org/download/
- Install MSYS2 for Flex/Bison from https://www.msys2.org/
- Run in MSYS2: `pacman -S flex bison`

#### Build
```bash
# Use MSYS2 terminal, not cmd.exe
cd /c/Users/YourUsername/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake -G "Unix Makefiles" ..
make
make test

# Alternative: Use Visual Studio generator (requires pre-built Flex/Bison)
cmake -G "Visual Studio 16 2019" ..
cmake --build .
cmake --build . --target RUN_TESTS
```

## Verification

After building, verify the installation:

```bash
# Show help
./tiny-compiler -h

# Run simple example
./tiny-compiler ../examples/simple.tiny

# Run with options
./tiny-compiler ../examples/factorial.tiny -i 5 -c

# Run tests
./test-codegen
```

## Troubleshooting

### Flex/Bison Not Found
```bash
# macOS
brew install flex bison

# Linux - Ubuntu/Debian
sudo apt-get install flex bison

# Linux - Fedora/RHEL
sudo dnf install flex bison

# Windows - MSYS2
pacman -S flex bison
```

### CMake Error: "Could not find FLEX"
```bash
# macOS with homebrew
cmake -DCMAKE_PREFIX_PATH=/usr/local/opt/flex:/usr/local/opt/bison ..

# Or uninstall Flex/Bison and reinstall
brew uninstall flex bison
brew install flex bison
brew link flex bison
```

### CMake Error: "Could not find BISON"
Same as above - ensure Bison is installed and CMake can find it.

### Lex/Yacc Parse Errors During Build
```bash
# Clean and rebuild
rm -rf build
mkdir build
cd build
cmake ..
make clean
make
```

### CMake Not Found
```bash
# macOS
brew install cmake

# Linux
sudo apt-get install cmake  # Ubuntu/Debian
sudo dnf install cmake      # Fedora

# Windows: Download from https://cmake.org/download/
```

### Compiler Not Found
```bash
# macOS - Use Clang (default)
cmake -DCMAKE_CXX_COMPILER=clang++ ..

# Linux - Use g++
cmake -DCMAKE_CXX_COMPILER=g++ ..

# Or specify during CMake generation
cmake -DCMAKE_CXX_COMPILER=/usr/bin/g++ ..
```

### Build Fails with C++17 Error
Ensure your compiler supports C++17:

```bash
# Check GCC version (need >= 5.0 for C++17)
g++ --version

# Check Clang version (need >= 5.0 for C++17)
clang++ --version

# Force C++ standard
cmake -DCMAKE_CXX_STANDARD=17 ..
```

### Tests Fail
```bash
# Run tests with verbose output
cd build
ctest --verbose

# Or run test executable directly
./test-codegen
```

## Build Configuration Options

### Debug Build
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### Release Build (Optimized)
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

### Clean Build
```bash
cd build
cmake --build . --target clean
# Or
rm -rf *
cmake ..
make
```

## Optimization Flags

### High Optimization
```bash
cmake -DCMAKE_CXX_FLAGS="-O3 -march=native" ..
```

### With Debugging Symbols
```bash
cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ..
```

## Installing Locally

To install the compiler in /usr/local/bin:

```bash
cd build
sudo make install
```

Then run from anywhere:
```bash
tiny-compiler examples/factorial.tiny
```

## Development Workflow

### Watch Mode (Rebuild on Changes)
```bash
# macOS with brew
brew install watchman
watchman-make -p 'src/**' 'include/**' -r 'cd build && make'
```

### Incremental Build
```bash
cd build
make  # Only rebuilds changed files
```

### Parallel Build
```bash
make -j4  # Use 4 processors
```

## IDE Integration

### VS Code
1. Install C/C++ extension by Microsoft
2. Open folder: `tiny-codegen-cpp`
3. Select CMake kit when prompted
4. Build with Ctrl+Shift+B

### CLion
1. Open project folder
2. CMake will auto-configure
3. Run/Debug from IDE

### Xcode (macOS)
```bash
cmake -G Xcode ..
open tiny-codegen-cpp.xcodeproj
```

## Docker Build

If you prefer containerized builds:

```bash
docker run -it -v $(pwd):/app ubuntu:latest
cd /app
apt-get update && apt-get install -y build-essential cmake
mkdir build && cd build
cmake .. && make
```
