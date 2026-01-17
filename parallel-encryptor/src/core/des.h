//`src/core/des.h`
#ifndef DES_H
#define DES_H

#include <stdint.h>
#include <stddef.h>

#define DES_BLOCK_SIZE 8
#define DES_KEY_SIZE 8

typedef struct {
    uint64_t subkeys[16];
} DES_Context;

// Core DES functions
void des_init(DES_Context* ctx, const uint8_t* key);
void des_encrypt_block(const DES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext);
void des_decrypt_block(const DES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext);

// Encryption modes
void des_encrypt_ecb(const DES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext, size_t length);
void des_decrypt_ecb(const DES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext, size_t length);

// Padding
size_t des_pad_pkcs7(uint8_t* data, size_t data_len, size_t buffer_size);
size_t des_unpad_pkcs7(const uint8_t* data, size_t data_len);

#endif // DES_H