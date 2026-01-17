# Parallel Encryptor: RSA, AES & DES

A comprehensive educational project demonstrating parallel encryption algorithms using C/C++, MPI, multithreading, and WebAssembly.

## 🎯 Project Overview

This project implements three major encryption algorithms (RSA, AES, DES) with multiple execution modes:
- **Sequential**: Standard single-threaded execution
- **Multithreaded**: pthread-based local parallelism
- **Distributed (MPI)**: Multi-process parallel execution
- **WebAssembly**: Browser-based client-side encryption

### Key Features

✨ Complete implementations of RSA, AES-128/192/256, and DES  
⚡ MPI-based distributed parallel processing  
🧵 Thread pool for local multi-core parallelism  
🌐 WebAssembly compilation for browser execution  
🎨 Modern web interface (ASP.NET Core MVC)  
📊 Performance metrics and comparison tools  
🧪 Comprehensive test suite  

## 🏗️ Architecture
```
┌─────────────────────────────────────────┐
│   Web Interface (ASP.NET Core MVC)      │
├─────────────────────────────────────────┤
│   REST API (FastAPI)                    │
├─────────────────────────────────────────┤
│   Encryption Core (C/C++)               │
│   ├── AES Implementation                │
│   ├── DES Implementation                │
│   └── RSA Implementation (GMP)          │
├─────────────────────────────────────────┤
│   Parallel Execution                    │
│   ├── MPI Controller                    │
│   └── Thread Pool                       │
└─────────────────────────────────────────┘
```

## 📋 Prerequisites

### System Requirements
- **OS**: Linux (Ubuntu 20.04+) or Windows (WSL2)
- **RAM**: 4GB minimum
- **Disk**: 2GB free space

### Software Dependencies
```bash
# C/C++ Compiler
sudo apt install build-essential

# MPI
sudo apt install openmpi-bin openmpi-common libopenmpi-dev

# GMP (for RSA)
sudo apt install libgmp-dev

# CMake
sudo apt install cmake

# Python 3.8+
sudo apt install python3 python3-pip

# .NET SDK 8.0
wget https://dot.net/v1/dotnet-install.sh
chmod +x dotnet-install.sh
./dotnet-install.sh --channel 8.0

# Emscripten (for WebAssembly)
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

## 🚀 Quick Start

### 1. Clone and Build
```bash
git clone <repository-url>
cd parallel-encryptor

# Build everything
chmod +x scripts/build_all.sh
./scripts/build_all.sh
```

### 2. Run Tests
```bash
chmod +x scripts/test_all.sh
./scripts/test_all.sh
```

### 3. Start the Application

**Terminal 1 - Backend API**:
```bash
cd backend
python app.py
```

**Terminal 2 - Frontend**:
```bash
cd frontend
dotnet run
```

**Terminal 3 - Open Browser**:
```bash
http://localhost:5000
```

## 📖 Usage Examples

### Command Line Interface

#### AES Encryption
```bash
./encryptor -a aes -m encrypt \
    -i plaintext.txt \
    -o ciphertext.txt \
    -k 0123456789abcdef0123456789abcdef
```

#### DES with MPI (4 processes)
```bash
mpirun -n 4 ./encryptor -a des -m encrypt \
    -i plaintext.txt \
    -o ciphertext.txt \
    -k 0123456789abcdef \
    --parallel mpi --use-mpi
```

#### AES Decryption
```bash
./encryptor -a aes -m decrypt \
    -i ciphertext.txt \
    -o decrypted.txt \
    -k 0123456789abcdef0123456789abcdef
```

### Web Interface

1. Navigate to `http://localhost:5000`
2. Select algorithm (AES/DES/RSA)
3. Choose mode (Encrypt/Decrypt)
4. Enter text and key
5. Select execution mode:
   - WebAssembly (browser-side)
   - Backend (server-side, with optional MPI)
6. Click "Process"

### Python API
```python
import requests

response = requests.post('http://localhost:8000/api/encrypt', json={
    'algorithm': 'AES',
    'mode': 'encrypt',
    'inputText': 'Hello, World!',
    'key': '0123456789abcdef0123456789abcdef',
    'useParallel': True,
    'parallelMode': 'thread'
})

print(response.json())
```

## 🧪 Testing

### Unit Tests
```bash
# Test AES
./test_aes

# Test DES
./test_des

# Test RSA
./test_rsa
```

### Performance Benchmarking
```bash
chmod +x scripts/run_mpi.sh
./scripts/run_mpi.sh
```

## 📊 Performance Metrics

Expected performance (encrypting 1MB file):

| Mode | Threads/Processes | Time | Speedup |
|------|------------------|------|---------|
| Sequential | 1 | 100ms | 1.0x |
| Threading | 4 | 30ms | 3.3x |
| MPI | 4 | 28ms | 3.6x |
| WASM | 1 (browser) | 150ms | 0.67x |

*Results may vary based on hardware*

## 🔒 Security Disclaimer

**⚠️ EDUCATIONAL USE ONLY ⚠️**

This implementation is for **educational purposes only** and should **NOT** be used in production environments. Reasons:

1. **No Secure RNG**: Uses standard `rand()` instead of cryptographically secure random number generation
2. **No Key Management**: Keys are handled in plaintext
3. **Timing Attacks**: Vulnerable to side-channel attacks
4. **Not Audited**: Code has not been security audited
5. **Simplified Implementations**: Some security features omitted for clarity

For production systems, use established libraries:
- **OpenSSL** for C/C++
- **crypto** module for Node.js
- **.NET Cryptography** for C#

## 📁 Project Structure
```
parallel-encryptor/
├── src/
│   ├── core/           # Encryption implementations
│   ├── parallel/       # MPI and threading
│   ├── wasm/           # WebAssembly bindings
│   └── main.c          # CLI entry point
├── frontend/           # ASP.NET Core MVC
├── backend/            # FastAPI server
├── tests/              # Unit tests
├── docs/               # Documentation
├── scripts/            # Build and run scripts
├── CMakeLists.txt      # CMake configuration
├── Makefile            # Make configuration
└── README.md           # This file
```

## 🤝 Contributing

This is an educational project. Contributions are welcome for:
- Bug fixes
- Documentation improvements
- Additional algorithms
- Performance optimizations
- Test coverage

## 📝 License

MIT License - See LICENSE file for details

## 👨‍💻 Author

**Abdul Rehman**  
Student ID: SP22-BCS-082  
Section: A  

**Course**: Parallel and Distributed Computing  
**Instructor**: Mam Muntha Amjad  
**Institution**: [Your University]

## 🙏 Acknowledgments

- NIST for algorithm specifications
- OpenMPI community
- Emscripten project
- GMP library authors

## 📚 References

1. FIPS 197: Advanced Encryption Standard (AES)
2. FIPS 46-3: Data Encryption Standard (DES)
3. RFC 8017: PKCS #1: RSA Cryptography Specifications
4. "Introduction to Parallel Computing" - Ananth Grama et al.
5. MPI: The Complete Reference - Marc Snir et al.

---

**Built with ❤️ for learning parallel computing and cryptography**
```

---

## Additional Configuration Files

#### `.gitignore`
```
# Build artifacts
build/
*.o
*.out
*.exe
encryptor
test_aes
test_des
test_rsa

# WASM output
frontend/wwwroot/wasm/*.js
frontend/wwwroot/wasm/*.wasm

# Python
__pycache__/
*.py[cod]
*$py.class
.venv/
venv/

# .NET
bin/
obj/
*.user
*.suo

# IDE
.vscode/
.idea/
*.swp
*.swo

# OS
.DS_Store
Thumbs.db

# Temp files
*.tmp
*.txt
!README.md
input.txt
output.txt
encrypted*.txt
decrypted*.txt

# Keys
*.pem
*.key
public_key.json
private_key.json