#include "wasm_bindings.h"
#include "../core/aes.h"
#include "../core/des.h"
#include "../core/rsa.h"
#include "../core/utils.h"
#include <stdlib.h>
#include <string.h>

uint8_t* wasm_malloc(size_t size) {
    return (uint8_t*)malloc(size);
}

void wasm_free(uint8_t* ptr) {
    free(ptr);
}

int wasm_aes_encrypt(const uint8_t* plaintext, size_t plain_len,
                     const uint8_t* key, size_t key_len,
                     uint8_t* ciphertext, size_t* cipher_len) {
    // Allocate buffer with padding
    size_t buffer_size = ((plain_len / AES_BLOCK_SIZE) + 1) * AES_BLOCK_SIZE;
    uint8_t* padded = (uint8_t*)malloc(buffer_size);
    if (!padded) return -1;
    
    memcpy(padded, plaintext, plain_len);
    size_t padded_len = aes_pad_pkcs7(padded, plain_len, buffer_size);
    
    AES_Context ctx;
    aes_init(&ctx, key, key_len);
    aes_encrypt_ecb(&ctx, padded, ciphertext, padded_len);
    
    *cipher_len = padded_len;
    free(padded);
    return 0;
}

int wasm_aes_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                     const uint8_t* key, size_t key_len,
                     uint8_t* plaintext, size_t* plain_len) {
    AES_Context ctx;
    aes_init(&ctx, key, key_len);
    
    uint8_t* temp = (uint8_t*)malloc(cipher_len);
    if (!temp) return -1;
    
    aes_decrypt_ecb(&ctx, ciphertext, temp, cipher_len);
    *plain_len = aes_unpad_pkcs7(temp, cipher_len);
    
    memcpy(plaintext, temp, *plain_len);
    free(temp);
    return 0;
}

int wasm_des_encrypt(const uint8_t* plaintext, size_t plain_len,
                     const uint8_t* key,
                     uint8_t* ciphertext, size_t* cipher_len) {
    // Allocate buffer with padding
    size_t buffer_size = ((plain_len / DES_BLOCK_SIZE) + 1) * DES_BLOCK_SIZE;
    uint8_t* padded = (uint8_t*)malloc(buffer_size);
    if (!padded) return -1;
    
    memcpy(padded, plaintext, plain_len);
    size_t padded_len = des_pad_pkcs7(padded, plain_len, buffer_size);
    
    DES_Context ctx;
    des_init(&ctx, key);
    des_encrypt_ecb(&ctx, padded, ciphertext, padded_len);
    
    *cipher_len = padded_len;
    free(padded);
    return 0;
}

int wasm_des_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                     const uint8_t* key,
                     uint8_t* plaintext, size_t* plain_len) {
    DES_Context ctx;
    des_init(&ctx, key);
    
    uint8_t* temp = (uint8_t*)malloc(cipher_len);
    if (!temp) return -1;
    
    des_decrypt_ecb(&ctx, ciphertext, temp, cipher_len);
    *plain_len = des_unpad_pkcs7(temp, cipher_len);
    
    memcpy(plaintext, temp, *plain_len);
    free(temp);
    return 0;
}

int wasm_rsa_generate_keys(int bits, char** n_hex, char** e_hex, char** d_hex) {
    RSA_KeyPair keypair;
    rsa_generate_keypair(&keypair, bits);
    
    *n_hex = mpz_get_str(NULL, 16, keypair.n);
    *e_hex = mpz_get_str(NULL, 16, keypair.e);
    *d_hex = mpz_get_str(NULL, 16, keypair.d);
    
    rsa_free_keypair(&keypair);
    return 0;
}

int wasm_rsa_encrypt(const uint8_t* plaintext, size_t plain_len,
                     const char* n_hex, const char* e_hex,
                     char** ciphertext_hex) {
    RSA_KeyPair keypair;
    mpz_init(keypair.n);
    mpz_init(keypair.e);
    
    if (mpz_set_str(keypair.n, n_hex, 16) != 0) return -1;
    if (mpz_set_str(keypair.e, e_hex, 16) != 0) return -1;
    
    mpz_t message, ciphertext;
    mpz_init(message);
    mpz_init(ciphertext);
    
    if (rsa_encode_message(plaintext, plain_len, message, keypair.n) != 0) {
        mpz_clear(message);
        mpz_clear(ciphertext);
        mpz_clear(keypair.n);
        mpz_clear(keypair.e);
        return -1;
    }
    
    rsa_encrypt(message, ciphertext, keypair.e, keypair.n);
    *ciphertext_hex = mpz_get_str(NULL, 16, ciphertext);
    
    mpz_clear(message);
    mpz_clear(ciphertext);
    mpz_clear(keypair.n);
    mpz_clear(keypair.e);
    return 0;
}

int wasm_rsa_decrypt(const char* ciphertext_hex,
                     const char* n_hex, const char* d_hex,
                     uint8_t* plaintext, size_t* plain_len) {
    RSA_KeyPair keypair;
    mpz_init(keypair.n);
    mpz_init(keypair.d);
    
    if (mpz_set_str(keypair.n, n_hex, 16) != 0) return -1;
    if (mpz_set_str(keypair.d, d_hex, 16) != 0) return -1;
    
    mpz_t ciphertext, message;
    mpz_init(ciphertext);
    mpz_init(message);
    
    if (mpz_set_str(ciphertext, ciphertext_hex, 16) != 0) {
        mpz_clear(ciphertext);
        mpz_clear(message);
        mpz_clear(keypair.n);
        mpz_clear(keypair.d);
        return -1;
    }
    
    rsa_decrypt(ciphertext, message, keypair.d, keypair.n);
    
    if (rsa_decode_message(message, plaintext, plain_len, keypair.n) != 0) {
        mpz_clear(ciphertext);
        mpz_clear(message);
        mpz_clear(keypair.n);
        mpz_clear(keypair.d);
        return -1;
    }
    
    mpz_clear(ciphertext);
    mpz_clear(message);
    mpz_clear(keypair.n);
    mpz_clear(keypair.d);
    return 0;
}