# Parallelism Implementation Guide

## MPI (Message Passing Interface)

### Design Pattern

The MPI implementation follows a master-worker pattern:

**Master Process (Rank 0)**:
- Reads input data
- Divides data into chunks
- Distributes chunks to workers
- Collects and reassembles results

**Worker Processes (Rank > 0)**:
- Receive chunk and key
- Perform encryption/decryption
- Send result back to master

### Example Usage
```bash
# Compile with MPI support
make encryptor

# Run with 4 processes
mpirun -n 4 ./encryptor -a aes -m encrypt -i input.txt -o output.txt -k 0123456789abcdef0123456789abcdef --parallel mpi --use-mpi
```

### Performance Tuning

- **Chunk Size**: Larger chunks reduce communication overhead
- **Process Count**: Optimal = number of CPU cores
- **Network**: For distributed systems, consider network latency

## Multithreading (Pthreads)

### Thread Pool Implementation

The thread pool maintains a queue of tasks and a fixed number of worker threads.

**Advantages**:
- Low overhead for thread creation
- Good for fine-grained parallelism
- Shared memory access

**Configuration**:
```c
ThreadPool* pool = thread_pool_create(4); // 4 threads
```

### Synchronization

- **Mutex**: Protects task queue
- **Condition Variable**: Signals task availability
- **Wait Function**: Ensures all tasks complete

## OpenMP (Optional Enhancement)

For simple loop parallelization, OpenMP can be added:
```c
#pragma omp
parallel for
for (int i = 0; i < num_blocks; i++) {
aes_encrypt_block(&ctx, plaintext + i16, ciphertext + i16);
}
## Benchmarking

Included scripts for performance comparison:
```bash
# Run benchmarks
./scripts/benchmark.sh
```

Expected speedup factors:
- 1 thread: 1.0x (baseline)
- 2 threads: 1.8x
- 4 threads: 3.2x
- MPI 4 processes: 3.5x (varies by network)