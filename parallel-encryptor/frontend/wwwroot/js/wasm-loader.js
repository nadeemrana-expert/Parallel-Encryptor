// WebAssembly Module Loader

let wasmModule = null;
let wasmReady = false;

// Stub functions in case WASM is not available
window.wasmAesEncrypt = async function(input, key) {
    throw new Error('WebAssembly module not loaded. Please use backend processing instead.');
};

window.wasmAesDecrypt = async function(input, key) {
    throw new Error('WebAssembly module not loaded. Please use backend processing instead.');
};

window.wasmDesEncrypt = async function(input, key) {
    throw new Error('WebAssembly module not loaded. Please use backend processing instead.');
};

window.wasmDesDecrypt = async function(input, key) {
    throw new Error('WebAssembly module not loaded. Please use backend processing instead.');
};

async function loadWasmModule() {
    try {
        console.log('Loading WebAssembly module...');
        
        // Load the Emscripten-generated module
        const EncryptorModule = await import('/wasm/encryptor.js');
        wasmModule = await EncryptorModule.default();
        
        wasmReady = true;
        console.log('WebAssembly module loaded successfully');
        return true;
    } catch (error) {
        console.error('Failed to load WebAssembly module:', error);
        return false;
    }
}

function hexToBytes(hex) {
    const bytes = new Uint8Array(hex.length / 2);
    for (let i = 0; i < hex.length; i += 2) {
        bytes[i / 2] = parseInt(hex.substring(i, i + 2), 16);
    }
    return bytes;
}

function bytesToHex(bytes) {
    return Array.from(bytes)
        .map(b => b.toString(16).padStart(2, '0'))
        .join('');
}

function stringToBytes(str) {
    return new TextEncoder().encode(str);
}

function bytesToString(bytes) {
    return new TextDecoder().decode(bytes);
}

// AES Encryption/Decryption functions
async function wasmAesEncrypt(input, key) {
    if (!wasmReady || !wasmModule) {
        await loadWasmModule();
    }
    
    if (!wasmModule || !wasmModule._aes_encrypt) {
        throw new Error('WebAssembly AES encryption not available');
    }
    
    try {
        const inputBytes = stringToBytes(input);
        const keyBytes = hexToBytes(key);
        
        const inputPtr = wasmModule._malloc(inputBytes.length);
        const keyPtr = wasmModule._malloc(keyBytes.length);
        const outputPtr = wasmModule._malloc(inputBytes.length + 16); // AES adds padding
        
        wasmModule.HEAPU8.set(inputBytes, inputPtr);
        wasmModule.HEAPU8.set(keyBytes, keyPtr);
        
        const outputLen = wasmModule._aes_encrypt(inputPtr, inputBytes.length, keyPtr, keyBytes.length, outputPtr);
        
        const outputBytes = wasmModule.HEAPU8.subarray(outputPtr, outputPtr + outputLen);
        const result = bytesToHex(outputBytes);
        
        wasmModule._free(inputPtr);
        wasmModule._free(keyPtr);
        wasmModule._free(outputPtr);
        
        return result;
    } catch (error) {
        throw new Error('AES encryption failed: ' + error.message);
    }
}

async function wasmAesDecrypt(input, key) {
    if (!wasmReady || !wasmModule) {
        await loadWasmModule();
    }
    
    if (!wasmModule || !wasmModule._aes_decrypt) {
        throw new Error('WebAssembly AES decryption not available');
    }
    
    try {
        const inputBytes = hexToBytes(input);
        const keyBytes = hexToBytes(key);
        
        const inputPtr = wasmModule._malloc(inputBytes.length);
        const keyPtr = wasmModule._malloc(keyBytes.length);
        const outputPtr = wasmModule._malloc(inputBytes.length);
        
        wasmModule.HEAPU8.set(inputBytes, inputPtr);
        wasmModule.HEAPU8.set(keyBytes, keyPtr);
        
        const outputLen = wasmModule._aes_decrypt(inputPtr, inputBytes.length, keyPtr, keyBytes.length, outputPtr);
        
        const outputBytes = wasmModule.HEAPU8.subarray(outputPtr, outputPtr + outputLen);
        const result = bytesToString(outputBytes);
        
        wasmModule._free(inputPtr);
        wasmModule._free(keyPtr);
        wasmModule._free(outputPtr);
        
        return result;
    } catch (error) {
        throw new Error('AES decryption failed: ' + error.message);
    }
}

// DES Encryption/Decryption functions
async function wasmDesEncrypt(input, key) {
    if (!wasmReady || !wasmModule) {
        await loadWasmModule();
    }
    
    if (!wasmModule || !wasmModule._des_encrypt) {
        throw new Error('WebAssembly DES encryption not available');
    }
    
    try {
        const inputBytes = stringToBytes(input);
        const keyBytes = hexToBytes(key);
        
        const inputPtr = wasmModule._malloc(inputBytes.length);
        const keyPtr = wasmModule._malloc(keyBytes.length);
        const outputPtr = wasmModule._malloc(inputBytes.length + 8); // DES adds padding
        
        wasmModule.HEAPU8.set(inputBytes, inputPtr);
        wasmModule.HEAPU8.set(keyBytes, keyPtr);
        
        const outputLen = wasmModule._des_encrypt(inputPtr, inputBytes.length, keyPtr, keyBytes.length, outputPtr);
        
        const outputBytes = wasmModule.HEAPU8.subarray(outputPtr, outputPtr + outputLen);
        const result = bytesToHex(outputBytes);
        
        wasmModule._free(inputPtr);
        wasmModule._free(keyPtr);
        wasmModule._free(outputPtr);
        
        return result;
    } catch (error) {
        throw new Error('DES encryption failed: ' + error.message);
    }
}

async function wasmDesDecrypt(input, key) {
    if (!wasmReady || !wasmModule) {
        await loadWasmModule();
    }
    
    if (!wasmModule || !wasmModule._des_decrypt) {
        throw new Error('WebAssembly DES decryption not available');
    }
    
    try {
        const inputBytes = hexToBytes(input);
        const keyBytes = hexToBytes(key);
        
        const inputPtr = wasmModule._malloc(inputBytes.length);
        const keyPtr = wasmModule._malloc(keyBytes.length);
        const outputPtr = wasmModule._malloc(inputBytes.length);
        
        wasmModule.HEAPU8.set(inputBytes, inputPtr);
        wasmModule.HEAPU8.set(keyBytes, keyPtr);
        
        const outputLen = wasmModule._des_decrypt(inputPtr, inputBytes.length, keyPtr, keyBytes.length, outputPtr);
        
        const outputBytes = wasmModule.HEAPU8.subarray(outputPtr, outputPtr + outputLen);
        const result = bytesToString(outputBytes);
        
        wasmModule._free(inputPtr);
        wasmModule._free(keyPtr);
        wasmModule._free(outputPtr);
        
        return result;
    } catch (error) {
        throw new Error('DES decryption failed: ' + error.message);
    }
}

// Export functions to window scope so encryption.js can use them
if (wasmReady) {
    window.wasmAesEncrypt = wasmAesEncrypt;
    window.wasmAesDecrypt = wasmAesDecrypt;
    window.wasmDesEncrypt = wasmDesEncrypt;
    window.wasmDesDecrypt = wasmDesDecrypt;
}

// Auto-load WASM module on page load
if (typeof window !== 'undefined') {
    window.addEventListener('DOMContentLoaded', () => {
        // Lazy load WASM only when needed
        console.log('WASM loader ready. Module will load on first use.');
    });
}