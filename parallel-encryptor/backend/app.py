from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
import subprocess
import tempfile
import os
import time
import platform
import base64

app = FastAPI(title="Parallel Encryptor API")

# CORS configuration
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

class EncryptionRequest(BaseModel):
    algorithm: str
    mode: str
    inputText: str
    key: str
    useParallel: bool = False
    parallelMode: str = "thread"

class EncryptionResponse(BaseModel):
    success: bool
    result: str = ""
    error: str = ""
    executionTime: float = 0.0

@app.get("/")
async def root():
    return {"message": "Parallel Encryptor API", "version": "1.0"}

@app.post("/api/encrypt", response_model=EncryptionResponse)
async def encrypt_data(request: EncryptionRequest):
    try:
        start_time = time.time()
        
        # Detect if we're on Windows and use WSL
        is_windows = platform.system() == 'Windows'
        
        if is_windows:
            # Create temp files in WSL filesystem directly
            timestamp = int(time.time() * 1000000)
            wsl_input = f"/tmp/input_{timestamp}.txt"
            wsl_output = f"/tmp/output_{timestamp}.txt"
            
            # Write input file via WSL
            write_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', 
                        f'echo -n {repr(request.inputText)} > {wsl_input}']
            subprocess.run(write_cmd, check=True, capture_output=True, text=True)
            
            # Build encryptor command
            encryptor_cmd = f"cd ~/parallel-encryptor && ./encryptor -a {request.algorithm.lower()} -m {request.mode} -i {wsl_input} -o {wsl_output} -k {request.key}"
            
            if request.useParallel and request.parallelMode == 'mpi':
                encryptor_cmd = f"cd ~/parallel-encryptor && mpirun -n 4 ./encryptor -a {request.algorithm.lower()} -m {request.mode} -i {wsl_input} -o {wsl_output} -k {request.key} --parallel mpi --use-mpi"
            elif request.useParallel:
                encryptor_cmd += f" --parallel {request.parallelMode}"
            
            # Execute in WSL
            cmd = ['wsl', '-d', 'Debian', 'bash', '-c', encryptor_cmd]
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
            
            if result.returncode != 0:
                raise Exception(f"Encryption failed: {result.stderr}")
            
            # Read output via WSL
            read_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', f'cat {wsl_output} | base64']
            read_result = subprocess.run(read_cmd, capture_output=True, text=True, check=True)
            output_b64 = read_result.stdout.strip()
            
            # Decode from base64
            output_bytes = base64.b64decode(output_b64)
            
            # Cleanup
            cleanup_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', f'rm -f {wsl_input} {wsl_output}']
            subprocess.run(cleanup_cmd)
            
        else:
            # Linux/Unix direct execution
            with tempfile.NamedTemporaryFile(mode='w', delete=False, suffix='.txt') as input_file:
                input_file.write(request.inputText)
                input_path = input_file.name
            
            output_path = tempfile.mktemp(suffix='.txt')
            
            cmd = [
                './encryptor',
                '-a', request.algorithm.lower(),
                '-m', request.mode,
                '-i', input_path,
                '-o', output_path,
                '-k', request.key
            ]
            
            if request.useParallel:
                cmd.extend(['--parallel', request.parallelMode])
                if request.parallelMode == 'mpi':
                    cmd.append('--use-mpi')
                    cmd = ['mpirun', '-n', '4'] + cmd
            
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
            
            if result.returncode != 0:
                raise Exception(f"Encryption failed: {result.stderr}")
            
            with open(output_path, 'rb') as f:
                output_bytes = f.read()
            
            os.unlink(input_path)
            os.unlink(output_path)
        
        # Convert output to appropriate format
        if request.mode == 'encrypt':
            output_text = base64.b64encode(output_bytes).decode('utf-8')
        else:
            # For decryption, try to decode as text
            try:
                output_text = output_bytes.decode('utf-8')
            except:
                output_text = output_bytes.decode('latin-1')
        
        execution_time = (time.time() - start_time) * 1000  # Convert to ms
        
        return EncryptionResponse(
            success=True,
            result=output_text,
            executionTime=execution_time
        )
        
    except Exception as e:
        return EncryptionResponse(
            success=False,
            error=str(e)
        )

@app.get("/health")
async def health_check():
    return {"status": "healthy"}

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)