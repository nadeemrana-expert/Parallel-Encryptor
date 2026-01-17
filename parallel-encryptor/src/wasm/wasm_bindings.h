#ifndef WASM_BINDINGS_H
#define WASM_BINDINGS_H

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

#include <stdint.h>
#include <stddef.h>

// Memory management for WASM
EMSCRIPTEN_KEEPALIVE uint8_t* wasm_malloc(size_t size);
EMSCRIPTEN_KEEPALIVE void wasm_free(uint8_t* ptr);

// AES functions
EMSCRIPTEN_KEEPALIVE int wasm_aes_encrypt(const uint8_t* plaintext, size_t plain_len,
                                           const uint8_t* key, size_t key_len,
                                           uint8_t* ciphertext, size_t* cipher_len);

EMSCRIPTEN_KEEPALIVE int wasm_aes_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                                           const uint8_t* key, size_t key_len,
                                           uint8_t* plaintext, size_t* plain_len);

// DES functions
EMSCRIPTEN_KEEPALIVE int wasm_des_encrypt(const uint8_t* plaintext, size_t plain_len,
                                           const uint8_t* key,
                                           uint8_t* ciphertext, size_t* cipher_len);

EMSCRIPTEN_KEEPALIVE int wasm_des_decrypt(const uint8_t* ciphertext, size_t cipher_len,
                                           const uint8_t* key,
                                           uint8_t* plaintext, size_t* plain_len);

// RSA functions
EMSCRIPTEN_KEEPALIVE int wasm_rsa_generate_keys(int bits, char** n_hex, char** e_hex, char** d_hex);
EMSCRIPTEN_KEEPALIVE int wasm_rsa_encrypt(const uint8_t* plaintext, size_t plain_len,
                                           const char* n_hex, const char* e_hex,
                                           char** ciphertext_hex);
EMSCRIPTEN_KEEPALIVE int wasm_rsa_decrypt(const char* ciphertext_hex,
                                           const char* n_hex, const char* d_hex,
                                           uint8_t* plaintext, size_t* plain_len);

#endif // WASM_BINDINGS_H