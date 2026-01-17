## System Overview

The Parallel Encryptor is a multi-tier cryptographic system designed to demonstrate various parallelization techniques in encryption algorithms.

### Architecture Layers

1. **Core Encryption Layer (C/C++)**
   - Pure implementations of RSA, AES, and DES
   - No external dependencies except GMP for RSA
   - Optimized for both sequential and parallel execution

2. **Parallelization Layer**
   - **MPI Controller**: Distributes encryption tasks across multiple nodes
   - **Thread Pool**: Local parallelism using pthreads
   - Automatic chunk distribution and result aggregation

3. **WebAssembly Layer**
   - Compiled from the same C codebase using Emscripten
   - Enables browser-based encryption
   - Memory-safe bindings for JavaScript interop

4. **API Layer (FastAPI)**
   - RESTful interface for encryption operations
   - Handles file I/O and process management
   - Integrates with compiled binaries

5. **Presentation Layer (ASP.NET Core MVC)**
   - Server-side rendered UI
   - WebAssembly integration for client-side encryption
   - Real-time performance metrics

### Data Flow
````
User Input → Frontend → [Choice: WASM or Backend]
                ↓                    ↓
             WASM Module      FastAPI Server
                ↓                    ↓
           Browser Crypto     C Binary (MPI/Threads)
                ↓                    ↓
             Result ← ← ← ← ← ← Result


Security Considerations
IMPORTANT: This is an educational project. The implementations:

Do NOT include secure random number generation for production
Do NOT implement proper key management
Do NOT include authentication or authorization
Are NOT audited for security vulnerabilities

Never use this system for protecting sensitive data in production.
Component Interactions
MPI Parallelization

Root process reads input and key
Data divided into chunks (aligned to block size)
Chunks distributed to worker processes via MPI_Send
Each process encrypts its chunk independently
Results gathered back to root via MPI_Recv
Root reassembles final ciphertext

Thread Pool Parallelization

Main thread creates thread pool
Tasks (encryption blocks) added to queue
Worker threads process tasks concurrently
Synchronization via mutex/condition variables
Main thread waits for completion

WebAssembly Bridge

JavaScript calls WASM-exported functions
Memory allocated in WASM heap
Data copied between JS and WASM
Encryption performed in WASM
Results copied back to JavaScript
WASM memory freed

Performance Characteristics

Sequential: Baseline performance
Threading: 2-4x speedup on multi-core systems
MPI: Linear speedup with number of processes (for large data)
WASM: 60-80% of native C performance in modern browsers