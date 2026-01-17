#include "rsa.h"
#include "utils.h"
#include <string.h>
#include <time.h>

// Miller-Rabin primality test helper
static int is_probably_prime(const mpz_t n, int iterations) {
    return mpz_probab_prime_p(n, iterations);
}

// Generate a random prime of specified bit length
static void generate_prime(mpz_t prime, int bits, gmp_randstate_t state) {
    mpz_t temp;
    mpz_init(temp);
    
    do {
        mpz_urandomb(prime, state, bits);
        mpz_setbit(prime, bits - 1); // Ensure it's the right bit length
        mpz_setbit(prime, 0);         // Ensure it's odd
    } while (!is_probably_prime(prime, 25));
    
    mpz_clear(temp);
}

void rsa_generate_keypair(RSA_KeyPair* keypair, int bits) {
    // Initialize GMP random state
    gmp_randstate_t state;
    gmp_randinit_default(state);
    gmp_randseed_ui(state, (unsigned long)time(NULL));
    
    // Initialize all mpz_t variables
    mpz_init(keypair->n);
    mpz_init(keypair->e);
    mpz_init(keypair->d);
    mpz_init(keypair->p);
    mpz_init(keypair->q);
    
    // Generate two large primes p and q
    int prime_bits = bits / 2;
    generate_prime(keypair->p, prime_bits, state);
    
    do {
        generate_prime(keypair->q, prime_bits, state);
    } while (mpz_cmp(keypair->p, keypair->q) == 0); // Ensure p != q
    
    // Calculate n = p * q
    mpz_mul(keypair->n, keypair->p, keypair->q);
    
    // Calculate φ(n) = (p-1)(q-1)
    mpz_t phi, p_minus_1, q_minus_1;
    mpz_init(phi);
    mpz_init(p_minus_1);
    mpz_init(q_minus_1);
    
    mpz_sub_ui(p_minus_1, keypair->p, 1);
    mpz_sub_ui(q_minus_1, keypair->q, 1);
    mpz_mul(phi, p_minus_1, q_minus_1);
    
    // Set e (commonly 65537)
    mpz_set_ui(keypair->e, RSA_PUBLIC_EXPONENT);
    
    // Calculate d = e^(-1) mod φ(n)
    if (mpz_invert(keypair->d, keypair->e, phi) == 0) {
        fprintf(stderr, "Error: Cannot compute modular inverse\n");
    }
    
    // Clean up
    mpz_clear(phi);
    mpz_clear(p_minus_1);
    mpz_clear(q_minus_1);
    gmp_randclear(state);
}

void rsa_free_keypair(RSA_KeyPair* keypair) {
    mpz_clear(keypair->n);
    mpz_clear(keypair->e);
    mpz_clear(keypair->d);
    mpz_clear(keypair->p);
    mpz_clear(keypair->q);
}

void rsa_encrypt(const mpz_t m, mpz_t c, const mpz_t e, const mpz_t n) {
    mpz_powm(c, m, e, n); // c = m^e mod n
}

void rsa_decrypt(const mpz_t c, mpz_t m, const mpz_t d, const mpz_t n) {
    mpz_powm(m, c, d, n); // m = c^d mod n
}

void rsa_export_public_key(const RSA_KeyPair* keypair, char** n_hex, char** e_hex) {
    *n_hex = mpz_get_str(NULL, 16, keypair->n);
    *e_hex = mpz_get_str(NULL, 16, keypair->e);
}

void rsa_export_private_key(const RSA_KeyPair* keypair, char** n_hex, char** d_hex) {
    *n_hex = mpz_get_str(NULL, 16, keypair->n);
    *d_hex = mpz_get_str(NULL, 16, keypair->d);
}

int rsa_import_public_key(RSA_KeyPair* keypair, const char* n_hex, const char* e_hex) {
    mpz_init(keypair->n);
    mpz_init(keypair->e);
    if (mpz_set_str(keypair->n, n_hex, 16) != 0) return -1;
    if (mpz_set_str(keypair->e, e_hex, 16) != 0) return -1;

    return 0;
}
int rsa_import_private_key(RSA_KeyPair* keypair, const char* n_hex, const char* d_hex) {
    mpz_init(keypair->n);
    mpz_init(keypair->d);
    if (mpz_set_str(keypair->n, n_hex, 16) != 0) return -1;
    if (mpz_set_str(keypair->d, d_hex, 16) != 0) return -1;

    return 0;
}

int rsa_encode_message(const uint8_t* message, size_t msg_len, mpz_t encoded, const mpz_t n) {
    // Simple encoding: convert message bytes to integer
    mpz_import(encoded, msg_len, 1, 1, 0, 0, message);
    // Check if message is too large
    if (mpz_cmp(encoded, n) >= 0) {
        return -1; // Message too large
    }

    return 0;
}
int rsa_decode_message(const mpz_t encoded, uint8_t* message, size_t* msg_len, const mpz_t n) {
    size_t count;
    mpz_export(message, &count, 1, 1, 0, 0, encoded);
    *msg_len = count;
    return 0;
}