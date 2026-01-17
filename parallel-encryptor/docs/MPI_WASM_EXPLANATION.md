# MPI and WebAssembly Triggering Explanation

## Overview

This project supports two parallel processing technologies:
1. **MPI (Message Passing Interface)** - Backend distributed computing
2. **WebAssembly (WASM)** - Browser-side processing

---

## MPI (Message Passing Interface)

### How It Works:
- **Triggered by**: Backend Python API (`backend/app.py`)
- **When**: User checks "Use Parallel Processing" AND selects "MPI (Distributed)" mode
- **Execution**: Backend explicitly starts MPI processes

### Triggering Process:

1. **Frontend** sends request with:
   ```json
   {
     "useParallel": true,
     "parallelMode": "mpi"
   }
   ```

2. **Backend** (`app.py` line 62-63) detects MPI mode:
   ```python
   if request.useParallel and request.parallelMode == 'mpi':
       encryptor_cmd = f"... mpirun -n 4 ./encryptor ... --parallel mpi --use-mpi"
   ```

3. **Backend executes** `mpirun -n 4` command:
   - `mpirun` is the MPI runtime launcher
   - `-n 4` means 4 parallel processes
   - Runs in WSL (Windows Subsystem for Linux) on Windows
   - Runs directly on Linux systems

4. **C Executable** (`encryptor`) receives MPI flags:
   - `--parallel mpi` - enables MPI parallel mode
   - `--use-mpi` - initializes MPI environment
   - MPI_Init() is called in `src/parallel/mpi_controller.c`

### Requirements:
- ✅ MPI library installed (e.g., OpenMPI, MPICH)
- ✅ C executable compiled with MPI support
- ✅ MPI runtime (`mpirun`) available in PATH
- ✅ WSL with MPI (on Windows)

### Important Notes:
- **MPI needs explicit starting** - Backend must call `mpirun` command
- **Not automatic** - Requires user selection in UI
- **Backend-only** - Runs on server, not in browser

---

## WebAssembly (WASM)

### How It Works:
- **Triggered by**: Frontend JavaScript (`frontend/wwwroot/js/encryption.js`)
- **When**: User checks "Use WebAssembly (Browser-side)" checkbox
- **Execution**: Browser loads and executes WASM module

### Triggering Process:

1. **Frontend** checks `useWasm` checkbox (line 139 in `encryption.js`):
   ```javascript
   const useWasm = useWasmCheckbox.checked;
   ```

2. **Frontend decides** processing method (line 165-168):
   ```javascript
   if (useWasm) {
       result = await processWithWasm(algorithm, mode, input, key);
   } else {
       result = await processWithBackend(algorithm, mode, input, key, ...);
   }
   ```

3. **WASM Loader** (`wasm-loader.js`) loads module on first use:
   - **Lazy loading** - Module loads only when first encryption is attempted
   - Loads from `/wasm/encryptor.js` (Emscripten-generated loader)
   - Auto-initializes `wasmModule` and `wasmReady` flags

4. **WASM Functions** execute in browser:
   - `wasmAesEncrypt()` / `wasmAesDecrypt()`
   - `wasmDesEncrypt()` / `wasmDesDecrypt()`
   - All processing happens **client-side** in browser

### Requirements:
- ✅ WASM module built (`frontend/wwwroot/wasm/encryptor.js` + `.wasm`)
- ✅ Modern browser with WebAssembly support
- ✅ Emscripten SDK (for building WASM, not runtime)

### Important Notes:
- **No explicit starting needed** - WASM loads automatically when used
- **Client-side only** - Runs entirely in browser, no backend calls
- **Lazy loading** - Module loads on first use, not on page load
- **No MPI** - WASM runs in browser, cannot use MPI (requires process management)

---

## Comparison Table

| Feature | MPI | WebAssembly |
|---------|-----|-------------|
| **Location** | Backend (Server) | Frontend (Browser) |
| **Trigger** | Backend command (`mpirun`) | Frontend checkbox |
| **Explicit Start** | ✅ Yes (via `mpirun`) | ❌ No (lazy loaded) |
| **Process Count** | 4 processes (configurable) | 1 (single-threaded WASM) |
| **Network** | Requires backend API call | No network (local only) |
| **Prerequisites** | MPI installed on server | WASM module compiled |
| **Use Case** | Large data, server resources | Client-side, privacy |

---

## User Flow

### Using MPI:
1. User checks "⚡ Use Parallel Processing"
2. User selects "🌐 MPI (Distributed)" from dropdown
3. User clicks "🚀 Process"
4. Frontend sends request to backend
5. **Backend explicitly starts** `mpirun -n 4 ./encryptor ...`
6. MPI processes execute on server
7. Result returned to frontend

### Using WebAssembly:
1. User checks "⚡ Use WebAssembly (Browser-side)"
2. User clicks "🚀 Process"
3. **Frontend lazy-loads** WASM module (if first use)
4. WASM functions execute in browser
5. Result displayed (no backend call)

### Using Standard (Neither):
1. User leaves both checkboxes unchecked
2. User clicks "🚀 Process"
3. Frontend sends request to backend
4. Backend runs single-threaded C executable
5. Result returned to frontend

---

## Code References

- **MPI Backend Trigger**: `backend/app.py` lines 62-65
- **WASM Frontend Trigger**: `frontend/wwwroot/js/encryption.js` lines 165-168
- **WASM Loader**: `frontend/wwwroot/js/wasm-loader.js`
- **MPI Implementation**: `src/parallel/mpi_controller.c`
- **WASM Bindings**: `src/wasm/wasm_bindings.c`
