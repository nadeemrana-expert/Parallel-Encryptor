#ifndef RSA_H
#define RSA_H

#include <stdint.h>
#include <stddef.h>
#include <gmp.h>

#define RSA_DEFAULT_BITS 2048
#define RSA_PUBLIC_EXPONENT 65537

typedef struct {
    mpz_t n;  // Modulus
    mpz_t e;  // Public exponent
    mpz_t d;  // Private exponent
    mpz_t p;  // First prime
    mpz_t q;  // Second prime
} RSA_KeyPair;

// Key generation
void rsa_generate_keypair(RSA_KeyPair* keypair, int bits);
void rsa_free_keypair(RSA_KeyPair* keypair);

// Encryption/Decryption
void rsa_encrypt(const mpz_t m, mpz_t c, const mpz_t e, const mpz_t n);
void rsa_decrypt(const mpz_t c, mpz_t m, const mpz_t d, const mpz_t n);

// Utility functions
void rsa_export_public_key(const RSA_KeyPair* keypair, char** n_hex, char** e_hex);
void rsa_export_private_key(const RSA_KeyPair* keypair, char** n_hex, char** d_hex);
int rsa_import_public_key(RSA_KeyPair* keypair, const char* n_hex, const char* e_hex);
int rsa_import_private_key(RSA_KeyPair* keypair, const char* n_hex, const char* d_hex);

// Message encoding/decoding
int rsa_encode_message(const uint8_t* message, size_t msg_len, mpz_t encoded, const mpz_t n);
int rsa_decode_message(const mpz_t encoded, uint8_t* message, size_t* msg_len, const mpz_t n);

#endif // RSA_H