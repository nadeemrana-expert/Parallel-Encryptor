#include "mpi_controller.h"
#include "../core/aes.h"
#include "../core/des.h"
#include "../core/utils.h"
#include <stdlib.h>
#include <string.h>

void mpi_controller_init(int* argc, char*** argv) {
    MPI_Init(argc, argv);
}

void mpi_controller_finalize() {
    MPI_Finalize();
}

int mpi_controller_get_rank() {
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    return rank;
}

int mpi_controller_get_size() {
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    return size;
}

static void process_aes_chunk(const uint8_t* input, size_t input_len,
                               uint8_t* output, const uint8_t* key,
                               size_t key_len, int encrypt) {
    AES_Context ctx;
    aes_init(&ctx, key, key_len);
    
    if (encrypt) {
        aes_encrypt_ecb(&ctx, input, output, input_len);
    } else {
        aes_decrypt_ecb(&ctx, input, output, input_len);
    }
}

static void process_des_chunk(const uint8_t* input, size_t input_len,
                               uint8_t* output, const uint8_t* key,
                               int encrypt) {
    DES_Context ctx;
    des_init(&ctx, key);
    
    if (encrypt) {
        des_encrypt_ecb(&ctx, input, output, input_len);
    } else {
        des_decrypt_ecb(&ctx, input, output, input_len);
    }
}

void mpi_parallel_encrypt(const uint8_t* plaintext, size_t plain_len,
                          uint8_t** ciphertext, size_t* cipher_len,
                          const uint8_t* key, size_t key_len,
                          Algorithm algorithm) {
    int rank = mpi_controller_get_rank();
    int size = mpi_controller_get_size();
    
    // Determine block size based on algorithm
    size_t block_size;
    switch (algorithm) {
        case ALG_AES:
            block_size = AES_BLOCK_SIZE;
            break;
        case ALG_DES:
            block_size = DES_BLOCK_SIZE;
            break;
        default:
            fprintf(stderr, "Unsupported algorithm for MPI\n");
            return;
    }
    
    // Root process: distribute work
    if (rank == 0) {
        // Pad data if necessary
        size_t padded_len = plain_len;
        if (plain_len % block_size != 0) {
            padded_len = ((plain_len / block_size) + 1) * block_size;
        }
        
        uint8_t* padded_data = (uint8_t*)safe_malloc(padded_len);
        memcpy(padded_data, plaintext, plain_len);
        
        if (algorithm == ALG_AES) {
            aes_pad_pkcs7(padded_data, plain_len, padded_len);
        } else {
            des_pad_pkcs7(padded_data, plain_len, padded_len);
        }
        
        // Calculate chunk size for each process
        size_t total_blocks = padded_len / block_size;
        size_t blocks_per_proc = total_blocks / size;
        size_t remainder = total_blocks % size;
        
        *cipher_len = padded_len;
        *ciphertext = (uint8_t*)safe_malloc(*cipher_len);
        
        // Send chunks to other processes
        size_t offset = 0;
        for (int i = 0; i < size; i++) {
            size_t proc_blocks = blocks_per_proc + (i < remainder ? 1 : 0);
            size_t proc_size = proc_blocks * block_size;
            
            if (i == 0) {
                // Process own chunk
                switch (algorithm) {
                    case ALG_AES:
                        process_aes_chunk(padded_data + offset, proc_size,
                                        *ciphertext + offset, key, key_len, 1);
                        break;
                    case ALG_DES:
                        process_des_chunk(padded_data + offset, proc_size,
                                        *ciphertext + offset, key, 1);
                        break;
                    default:
                        break;
                }
            } else {
                // Send chunk to other process
                MPI_Send(&proc_size, 1, MPI_UNSIGNED_LONG, i, TAG_TASK_DATA, MPI_COMM_WORLD);
                MPI_Send(padded_data + offset, proc_size, MPI_UNSIGNED_CHAR, i, TAG_TASK_DATA, MPI_COMM_WORLD);
                
                // Receive result
                MPI_Recv(*ciphertext + offset, proc_size, MPI_UNSIGNED_CHAR, i, TAG_RESULT_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
            
            offset += proc_size;
        }
        
        safe_free(padded_data);
    } else {
        // Worker process: receive chunk, process, send back
        size_t chunk_size;
        MPI_Recv(&chunk_size, 1, MPI_UNSIGNED_LONG, 0, TAG_TASK_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        uint8_t* chunk = (uint8_t*)safe_malloc(chunk_size);
        MPI_Recv(chunk, chunk_size, MPI_UNSIGNED_CHAR, 0, TAG_TASK_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        uint8_t* result = (uint8_t*)safe_malloc(chunk_size);
        
        switch (algorithm) {
            case ALG_AES:
                process_aes_chunk(chunk, chunk_size, result, key, key_len, 1);
                break;
            case ALG_DES:
                process_des_chunk(chunk, chunk_size, result, key, 1);
                break;
            default:
                break;
        }
        
        MPI_Send(result, chunk_size, MPI_UNSIGNED_CHAR, 0, TAG_RESULT_DATA, MPI_COMM_WORLD);
        
        safe_free(chunk);
        safe_free(result);
    }
}

void mpi_parallel_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                          uint8_t** plaintext, size_t* plain_len,
                          const uint8_t* key, size_t key_len,
                          Algorithm algorithm) {
    int rank = mpi_controller_get_rank();
    int size = mpi_controller_get_size();
    
    // Determine block size based on algorithm
    size_t block_size;
    switch (algorithm) {
        case ALG_AES:
            block_size = AES_BLOCK_SIZE;
            break;
        case ALG_DES:
            block_size = DES_BLOCK_SIZE;
            break;
        default:
            fprintf(stderr, "Unsupported algorithm for MPI\n");
            return;
    }
    
    // Root process: distribute work
    if (rank == 0) {
        // Calculate chunk size for each process
        size_t total_blocks = cipher_len / block_size;
        size_t blocks_per_proc = total_blocks / size;
        size_t remainder = total_blocks % size;
        
        *plain_len = cipher_len;
        *plaintext = (uint8_t*)safe_malloc(*plain_len);
        
        // Send chunks to other processes
        size_t offset = 0;
        for (int i = 0; i < size; i++) {
            size_t proc_blocks = blocks_per_proc + (i < remainder ? 1 : 0);
            size_t proc_size = proc_blocks * block_size;
            
            if (i == 0) {
                // Process own chunk
                switch (algorithm) {
                    case ALG_AES:
                        process_aes_chunk(ciphertext + offset, proc_size,
                                        *plaintext + offset, key, key_len, 0);
                        break;
                    case ALG_DES:
                        process_des_chunk(ciphertext + offset, proc_size,
                                        *plaintext + offset, key, 0);
                        break;
                    default:
                        break;
                }
            } else {
                // Send chunk to other process
                MPI_Send(&proc_size, 1, MPI_UNSIGNED_LONG, i, TAG_TASK_DATA, MPI_COMM_WORLD);
                MPI_Send(ciphertext + offset, proc_size, MPI_UNSIGNED_CHAR, i, TAG_TASK_DATA, MPI_COMM_WORLD);
                
                // Receive result
                MPI_Recv(*plaintext + offset, proc_size, MPI_UNSIGNED_CHAR, i, TAG_RESULT_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
            
            offset += proc_size;
        }
        
        // Unpad
        if (algorithm == ALG_AES) {
            *plain_len = aes_unpad_pkcs7(*plaintext, *plain_len);
        } else {
            *plain_len = des_unpad_pkcs7(*plaintext, *plain_len);
        }
    } else {
        // Worker process: receive chunk, process, send back
        size_t chunk_size;
        MPI_Recv(&chunk_size, 1, MPI_UNSIGNED_LONG, 0, TAG_TASK_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        uint8_t* chunk = (uint8_t*)safe_malloc(chunk_size);
        MPI_Recv(chunk, chunk_size, MPI_UNSIGNED_CHAR, 0, TAG_TASK_DATA, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        uint8_t* result = (uint8_t*)safe_malloc(chunk_size);
        
        switch (algorithm) {
            case ALG_AES:
                process_aes_chunk(chunk, chunk_size, result, key, key_len, 0);
                break;
            case ALG_DES:
                process_des_chunk(chunk, chunk_size, result, key, 0);
                break;
            default:
                break;
        }
        
        MPI_Send(result, chunk_size, MPI_UNSIGNED_CHAR, 0, TAG_RESULT_DATA, MPI_COMM_WORLD);
        
        safe_free(chunk);
        safe_free(result);
    }
}