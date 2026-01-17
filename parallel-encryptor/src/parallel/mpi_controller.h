#ifndef MPI_CONTROLLER_H
#define MPI_CONTROLLER_H

#include <mpi.h>
#include <stddef.h>
#include <stdint.h>

// MPI tags for different message types
#define TAG_TASK_DATA 100
#define TAG_RESULT_DATA 200
#define TAG_TERMINATE 300

// Encryption algorithm types
typedef enum {
    ALG_AES,
    ALG_DES,
    ALG_RSA
} Algorithm;

// Task structure for MPI distribution
typedef struct {
    Algorithm algorithm;
    uint8_t* data;
    size_t data_len;
    uint8_t* key;
    size_t key_len;
    int encrypt; // 1 for encrypt, 0 for decrypt
} MPITask;

// Result structure
typedef struct {
    uint8_t* data;
    size_t data_len;
    int status; // 0 for success, -1 for error
} MPIResult;

// MPI controller functions
void mpi_controller_init(int* argc, char*** argv);
void mpi_controller_finalize();
int mpi_controller_get_rank();
int mpi_controller_get_size();

// Parallel encryption functions
void mpi_parallel_encrypt(const uint8_t* plaintext, size_t plain_len,
                          uint8_t** ciphertext, size_t* cipher_len,
                          const uint8_t* key, size_t key_len,
                          Algorithm algorithm);

void mpi_parallel_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                          uint8_t** plaintext, size_t* plain_len,
                          const uint8_t* key, size_t key_len,
                          Algorithm algorithm);
#endif // MPI_CONTROLLER_H