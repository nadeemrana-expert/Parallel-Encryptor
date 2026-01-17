# WebAssembly Integration Guide

## Build Process

### Prerequisites

- Emscripten SDK (emsdk)
- Installation: https://emscripten.org/docs/getting_started/downloads.html

### Compilation
```bash
# Make build script executable
chmod +x build_wasm.sh

# Build WASM modules
./build_wasm.sh
```

### Output Files

- `encryptor.js`: Emscripten-generated JavaScript loader
- `encryptor.wasm`: Compiled WebAssembly binary

## JavaScript Integration

### Loading the Module
```javascript
const EncryptorModule = await import('/wasm/encryptor.js');
const wasmModule = await EncryptorModule.default();
```

### Memory Management

**CRITICAL**: Always free allocated memory:
```javascript
const ptr = wasmModule._wasm_malloc(100);
// ... use memory ...
wasmModule._wasm_free(ptr);
```

### Data Marshalling

**JavaScript → WASM**:
```javascript
const data = new Uint8Array([1, 2, 3, 4]);
const ptr = wasmModule._wasm_malloc(data.length);
wasmModule.HEAPU8.set(data, ptr);
```

**WASM → JavaScript**:
```javascript
const result = new Uint8Array(
    wasmModule.HEAPU8.buffer,
    resultPtr,
    resultLength
);
```

## Performance Optimization

### Compiler Flags
```bash
-O3                      # Maximum optimization
-s ALLOW_MEMORY_GROWTH=1 # Dynamic memory
-s MODULARIZE=1          # ES6 module
```

### Best Practices

1. **Batch Operations**: Process multiple blocks per call
2. **Minimize Copies**: Reuse buffers when possible
3. **Pre-allocate**: Allocate memory once for repeated operations

## Limitations

- **No GMP**: RSA requires GMP which is difficult to compile to WASM
- **Browser Restrictions**: File system access limited
- **Memory Limits**: Typically 2GB maximum

## Security Notes

- WASM code runs in browser sandbox
- No access to operating system
- Memory is isolated from JavaScript heap
- Still vulnerable to timing attacks