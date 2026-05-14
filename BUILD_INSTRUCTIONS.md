# Build Instructions for TINY Compiler (C++)

## Platform-Specific Setup

### macOS

#### Prerequisites
```bash
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install required tools
brew install cmake
brew install llvm  # Or use Apple Clang
```

#### Build
```bash
cd /Users/chinmayabharadwajhs/SSCD/tiny-codegen-cpp
mkdir build
cd build
cmake ..
make
make test
```

### Linux (Ubuntu/Debian)

#### Prerequisites
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git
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

### Linux (Fedora/RHEL)

#### Prerequisites
```bash
sudo dnf install gcc-c++ cmake make git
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

### Windows (MinGW)

#### Prerequisites
- Install CMake from https://cmake.org/download/
- Install MinGW from http://www.mingw.org/
- Add CMake and MinGW to PATH

#### Build
```bash
cd C:\SSCD\tiny-codegen-cpp
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
mingw32-make test
```

### Windows (Visual Studio)

#### Prerequisites
- Install Visual Studio 2019 or 2022 with C++ workload
- Install CMake

#### Build
```bash
cd C:\SSCD\tiny-codegen-cpp
mkdir build
cd build
cmake -G "Visual Studio 16 2019" ..  # Or "Visual Studio 17 2022"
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
