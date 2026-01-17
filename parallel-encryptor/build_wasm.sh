#!/bin/bash

# Build script for WebAssembly compilation
# Requires Emscripten SDK (emsdk)

echo "Building WebAssembly modules..."

# Check if emcc is available
if ! command -v emcc &> /dev/null; then
    echo "Error: emcc not found. Please install Emscripten SDK."
    echo "Visit: https://emscripten.org/docs/getting_started/downloads.html"
    exit 1
fi

# Create output directory
mkdir -p frontend/wwwroot/wasm

# Build AES/DES module (without GMP for browser compatibility)
echo "Building AES/DES WASM module..."
emcc -O3 \
    -s WASM=1 \
    -s EXPORTED_FUNCTIONS='["_wasm_malloc","_wasm_free","_wasm_aes_encrypt","_wasm_aes_decrypt","_wasm_des_encrypt","_wasm_des_decrypt"]' \
    -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME='EncryptorModule' \
    -I./src \
    src/core/utils.c \
    src/core/aes.c \
    src/core/des.c \
    src/wasm/wasm_bindings.c \
    -o frontend/wwwroot/wasm/encryptor.js

# Note: RSA requires GMP which is challenging to compile to WASM
# For production, consider using a JavaScript RSA library or compile GMP to WASM separately

echo "WASM build complete!"
echo "Output files:"
echo "  - frontend/wwwroot/wasm/encryptor.js"
echo "  - frontend/wwwroot/wasm/encryptor.wasm"