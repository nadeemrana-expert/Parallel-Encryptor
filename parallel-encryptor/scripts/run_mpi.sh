#!/bin/bash

# Run MPI encryption example

echo "Running MPI Parallel Encryption Example"
echo "========================================"

# Create test file
echo "This is a test message for parallel encryption using MPI. The message should be long enough to demonstrate parallelization benefits." > input.txt

# Generate random key
KEY="0123456789abcdef0123456789abcdef"

echo "Input file: input.txt"
echo "Key: $KEY"
echo ""

# Run with different process counts
for N_PROC in 1 2 4 8; do
    echo "Running with $N_PROC processes..."
    time mpirun -n $N_PROC ./encryptor \
        -a aes \
        -m encrypt \
        -i input.txt \
        -o encrypted_$N_PROC.txt \
        -k $KEY \
        --parallel mpi \
        --use-mpi
    echo ""
done

echo "Encryption complete. Output files: encrypted_*.txt"