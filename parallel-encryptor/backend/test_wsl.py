import subprocess
import time

# Test WSL integration directly
print("Testing WSL integration...")

input_text = "Hello World Test"
timestamp = int(time.time() * 1000000)
wsl_input = f"/tmp/input_{timestamp}.txt"
wsl_output = f"/tmp/output_{timestamp}.txt"

print(f"WSL input: {wsl_input}")
print(f"WSL output: {wsl_output}")

# Write input file via WSL
print("\nWriting input file...")
write_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', 
            f'echo -n {repr(input_text)} > {wsl_input}']
write_result = subprocess.run(write_cmd, capture_output=True, text=True)
print(f"Write result: {write_result.returncode}")

# Build and execute encryptor command
cmd_str = f"cd ~/parallel-encryptor && ./encryptor -a aes -m encrypt -i {wsl_input} -o {wsl_output} -k 0123456789abcdef0123456789abcdef"
print(f"\nCommand: {cmd_str}")

print("\nExecuting encryption...")
result = subprocess.run(['wsl', '-d', 'Debian', 'bash', '-c', cmd_str],
                       capture_output=True, text=True, timeout=30)

print(f"Return code: {result.returncode}")
print(f"Stdout: {result.stdout}")
print(f"Stderr: {result.stderr}")

# Read output via WSL
if result.returncode == 0:
    print("\nReading output...")
    read_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', f'cat {wsl_output} | base64']
    read_result = subprocess.run(read_cmd, capture_output=True, text=True)
    output_b64 = read_result.stdout.strip()
    print(f"Output (base64): {output_b64[:100]}...")
    
    # Cleanup
    cleanup_cmd = ['wsl', '-d', 'Debian', 'bash', '-c', f'rm -f {wsl_input} {wsl_output}']
    subprocess.run(cleanup_cmd)
    print("\nCleaned up temp files")

print("\nTest complete!")
