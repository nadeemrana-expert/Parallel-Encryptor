#!/bin/bash

# Build all components

set -e

echo "========================================="
echo "Building Parallel Encryptor"
echo "========================================="

# Build C/C++ components
echo "Building native binaries..."
mkdir -p build
cd build
cmake ..
make -j$(nproc)
cd ..

echo "✓ Native binaries built"

# Build WebAssembly
echo "Building WebAssembly modules..."
./build_wasm.sh

echo "✓ WebAssembly modules built"

# Build tests
echo "Building tests..."
make tests

echo "✓ Tests built"

# Build backend (Python)
echo "Setting up Python backend..."
cd backend
pip install -r requirements.txt
cd ..

echo "✓ Backend dependencies installed"

# Build frontend (ASP.NET Core)
echo "Building frontend..."
cd frontend
dotnet build
cd ..

echo "✓ Frontend built"

echo ""
echo "========================================="
echo "Build Complete!"
echo "========================================="
echo ""
echo "To run the system:"
echo "1. Start backend: cd backend && python app.py"
echo "2. Start frontend: cd frontend && dotnet run"
echo "3. Open browser: http://localhost:5000"