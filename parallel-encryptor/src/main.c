#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/aes.h"
#include "core/des.h"
#include "core/rsa.h"
#include "core/utils.h"
#include "parallel/mpi_controller.h"
#include "parallel/thread_pool.h"

void print_usage(const char* program_name) {
    printf("Usage: %s [OPTIONS]\n", program_name);
    printf("Options:\n");
    printf("  -a, --algorithm <aes|des|rsa>  Select encryption algorithm\n");
    printf("  -m, --mode <encrypt|decrypt>   Select operation mode\n");
    printf("  -i, --input <file>             Input file\n");
    printf("  -o, --output <file>            Output file\n");
    printf("  -k, --key <hex_string>         Encryption key (hex)\n");
    printf("  --parallel <mpi|thread>        Use parallel execution\n");
    printf("  -h, --help                     Show this help message\n");
}

int main(int argc, char** argv) {
    // Initialize MPI (will be no-op if not using MPI)
    int mpi_initialized = 0;
    
    if (argc > 1 && strcmp(argv[argc-1], "--use-mpi") == 0) {
        mpi_controller_init(&argc, &argv);
        mpi_initialized = 1;
    }
    
    // Parse command line arguments
    char* algorithm = NULL;
    char* mode = NULL;
    char* input_file = NULL;
    char* output_file = NULL;
    char* key_hex = NULL;
    char* parallel_mode = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--algorithm") == 0) {
            algorithm = argv[++i];
        } else if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--mode") == 0) {
            mode = argv[++i];
        } else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "-k") == 0 || strcmp(argv[i], "--key") == 0) {
            key_hex = argv[++i];
        } else if (strcmp(argv[i], "--parallel") == 0) {
            parallel_mode = argv[++i];
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            if (mpi_initialized) mpi_controller_finalize();
            return 0;
        }
    }

    // Validate input
    if (!algorithm || !mode || !input_file || !output_file) {
        fprintf(stderr, "Error: Missing required arguments\n");
        print_usage(argv[0]);
        if (mpi_initialized) mpi_controller_finalize();
        return 1;
    }

    // Read input file
    uint8_t* input_data = NULL;
    size_t input_len = 0;

    if (read_file(input_file, &input_data, &input_len) != 0) {
        fprintf(stderr, "Error: Cannot read input file\n");
        if (mpi_initialized) mpi_controller_finalize();
        return 1;
    }

    printf("Read %zu bytes from %s\n", input_len, input_file);

    uint8_t* output_data = NULL;
    size_t output_len = 0;

    // Process based on algorithm
    if (strcmp(algorithm, "aes") == 0) {
        if (!key_hex) {
            fprintf(stderr, "Error: AES requires a key\n");
            safe_free(input_data);
            if (mpi_initialized) mpi_controller_finalize();
            return 1;
        }
        
        // Parse key
        size_t key_len = strlen(key_hex) / 2;
        uint8_t* key = (uint8_t*)safe_malloc(key_len);
        hex_to_bytes(key_hex, key, key_len);
        
        if (strcmp(mode, "encrypt") == 0) {
            if (parallel_mode && strcmp(parallel_mode, "mpi") == 0 && mpi_initialized) {
                mpi_parallel_encrypt(input_data, input_len, &output_data, &output_len,
                                key, key_len, ALG_AES);
            } else {
                // Sequential encryption
                size_t buffer_size = ((input_len / AES_BLOCK_SIZE) + 1) * AES_BLOCK_SIZE;
                uint8_t* padded = (uint8_t*)safe_malloc(buffer_size);
                memcpy(padded, input_data, input_len);
                size_t padded_len = aes_pad_pkcs7(padded, input_len, buffer_size);
                
                output_data = (uint8_t*)safe_malloc(padded_len);
                output_len = padded_len;
                
                AES_Context ctx;
                aes_init(&ctx, key, key_len);
                aes_encrypt_ecb(&ctx, padded, output_data, padded_len);
                
                safe_free(padded);
            }
        } else if (strcmp(mode, "decrypt") == 0) {
            if (parallel_mode && strcmp(parallel_mode, "mpi") == 0 && mpi_initialized) {
                mpi_parallel_decrypt(input_data, input_len, &output_data, &output_len,
                                key, key_len, ALG_AES);
            } else {
                // Sequential decryption
                output_data = (uint8_t*)safe_malloc(input_len);
                
                AES_Context ctx;
                aes_init(&ctx, key, key_len);
                aes_decrypt_ecb(&ctx, input_data, output_data, input_len);
                
                output_len = aes_unpad_pkcs7(output_data, input_len);
            }
        }
        
        safe_free(key);
    } else if (strcmp(algorithm, "des") == 0) {
        if (!key_hex) {
            fprintf(stderr, "Error: DES requires a key\n");
            safe_free(input_data);
            if (mpi_initialized) mpi_controller_finalize();
            return 1;
        }
        
        // Parse key
        uint8_t key[DES_KEY_SIZE];
        hex_to_bytes(key_hex, key, DES_KEY_SIZE);
        
        if (strcmp(mode, "encrypt") == 0) {
            if (parallel_mode && strcmp(parallel_mode, "mpi") == 0 && mpi_initialized) {
                mpi_parallel_encrypt(input_data, input_len, &output_data, &output_len,
                                key, DES_KEY_SIZE, ALG_DES);
            } else {
                // Sequential encryption
                size_t buffer_size = ((input_len / DES_BLOCK_SIZE) + 1) * DES_BLOCK_SIZE;
                uint8_t* padded = (uint8_t*)safe_malloc(buffer_size);
                memcpy(padded, input_data, input_len);
                size_t padded_len = des_pad_pkcs7(padded, input_len, buffer_size);
                
                output_data = (uint8_t*)safe_malloc(padded_len);
                output_len = padded_len;
                
                DES_Context ctx;
                des_init(&ctx, key);
                des_encrypt_ecb(&ctx, padded, output_data, padded_len);
                
                safe_free(padded);
            }
        } else if (strcmp(mode, "decrypt") == 0) {
            if (parallel_mode && strcmp(parallel_mode, "mpi") == 0 && mpi_initialized) {
                mpi_parallel_decrypt(input_data, input_len, &output_data, &output_len,
                                key, DES_KEY_SIZE, ALG_DES);
            } else {
                // Sequential decryption
                output_data = (uint8_t*)safe_malloc(input_len);
                
                DES_Context ctx;
                des_init(&ctx, key);
                des_decrypt_ecb(&ctx, input_data, output_data, input_len);
                
                output_len = des_unpad_pkcs7(output_data, input_len);
            }
        }
    } else if (strcmp(algorithm, "rsa") == 0) {
        fprintf(stderr, "RSA not yet implemented in CLI\n");
        safe_free(input_data);
        if (mpi_initialized) mpi_controller_finalize();
        return 1;
    } else {
        fprintf(stderr, "Error: Unknown algorithm: %s\n", algorithm);
        safe_free(input_data);
        if (mpi_initialized) mpi_controller_finalize();
        return 1;
    }

    // Write output file
    if (write_file(output_file, output_data, output_len) != 0) {
        fprintf(stderr, "Error: Cannot write output file\n");
        safe_free(input_data);
        safe_free(output_data);
        if (mpi_initialized) mpi_controller_finalize();
        return 1;
    }

    printf("Wrote %zu bytes to %s\n", output_len, output_file);

    safe_free(input_data);
    safe_free(output_data);

    if (mpi_initialized) {
        mpi_controller_finalize();
    }

    return 0;
}