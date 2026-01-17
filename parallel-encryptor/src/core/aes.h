#ifndef AES_H
#define AES_H

#include <stdint.h>
#include <stddef.h>

#define AES_BLOCK_SIZE 16
#define AES_128_KEY_SIZE 16
#define AES_192_KEY_SIZE 24
#define AES_256_KEY_SIZE 32
#define AES_128_ROUNDS 10
#define AES_192_ROUNDS 12
#define AES_256_ROUNDS 14

typedef struct {
    uint8_t round_keys[240]; // Max: 15 rounds * 16 bytes
    int num_rounds;
    int key_size;
} AES_Context;

// Core AES functions
void aes_init(AES_Context* ctx, const uint8_t* key, int key_size);
void aes_encrypt_block(const AES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext);
void aes_decrypt_block(const AES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext);

// Encryption modes
void aes_encrypt_ecb(const AES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext, size_t length);
void aes_decrypt_ecb(const AES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext, size_t length);

// Padding
size_t aes_pad_pkcs7(uint8_t* data, size_t data_len, size_t buffer_size);
size_t aes_unpad_pkcs7(const uint8_t* data, size_t data_len);

#endif // AES_H