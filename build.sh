#!/bin/bash

set -e

echo "Building Hello World Server with co_await..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake ..

# Build
make -j$(nproc)

echo "Build complete!"
echo ""
echo "To run the server:"
echo "  cd build && ./hello_server"
echo ""
echo "To run tests (start server first):"
echo "  cd build && make run_tests"