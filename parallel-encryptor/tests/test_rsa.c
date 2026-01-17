#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../src/core/rsa.h"
#include "../src/core/utils.h"

void test_rsa_basic() {
    printf("Testing RSA key generation and encryption/decryption...\n");
    
    RSA_KeyPair keypair;
    rsa_generate_keypair(&keypair, 1024);
    
    const char* message = "Hello, RSA!";
    mpz_t encoded, encrypted, decrypted;
    mpz_init(encoded);
    mpz_init(encrypted);
    mpz_init(decrypted);
    
    // Encode and encrypt
    int result = rsa_encode_message((const uint8_t*)message, strlen(message), encoded, keypair.n);
    assert(result == 0);
    
    rsa_encrypt(encoded, encrypted, keypair.e, keypair.n);
    rsa_decrypt(encrypted, decrypted, keypair.d, keypair.n);
    
    // Decode
    uint8_t decrypted_msg[256];
    size_t decrypted_len;
    rsa_decode_message(decrypted, decrypted_msg, &decrypted_len, keypair.n);
    
    assert(decrypted_len == strlen(message));
    assert(memcmp(message, decrypted_msg, decrypted_len) == 0);
    
    mpz_clear(encoded);
    mpz_clear(encrypted);
    mpz_clear(decrypted);
    rsa_free_keypair(&keypair);
    
    printf("✓ RSA basic test passed\n");
}

int main() {
    printf("=== RSA Test Suite ===\n");
    test_rsa_basic();
    printf("\nAll RSA tests passed!\n");
    return 0;
}