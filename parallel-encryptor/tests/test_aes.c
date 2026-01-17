#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../src/core/aes.h"
#include "../src/core/utils.h"

void test_aes_128() {
    printf("Testing AES-128...\n");
    
    uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    
    uint8_t plaintext[16] = {
        0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
        0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34
    };
    
    uint8_t ciphertext[16];
    uint8_t decrypted[16];
    
    AES_Context ctx;
    aes_init(&ctx, key, 16);
    
    aes_encrypt_block(&ctx, plaintext, ciphertext);
    aes_decrypt_block(&ctx, ciphertext, decrypted);
    
    assert(memcmp(plaintext, decrypted, 16) == 0);
    printf("✓ AES-128 test passed\n");
}

void test_aes_ecb() {
    printf("Testing AES-128 ECB mode...\n");
    
    const char* message = "This is a test message for AES encryption!";
    size_t msg_len = strlen(message);
    
    uint8_t key[16];
    for (int i = 0; i < 16; i++) key[i] = i;
    
    // Pad message
    size_t buffer_size = ((msg_len / 16) + 1) * 16;
    uint8_t* padded = (uint8_t*)malloc(buffer_size);
    memcpy(padded, message, msg_len);
    size_t padded_len = aes_pad_pkcs7(padded, msg_len, buffer_size);
    
    // Encrypt
    uint8_t* ciphertext = (uint8_t*)malloc(padded_len);
    AES_Context ctx;
    aes_init(&ctx, key, 16);
    aes_encrypt_ecb(&ctx, padded, ciphertext, padded_len);
    
    // Decrypt
    uint8_t* decrypted = (uint8_t*)malloc(padded_len);
    aes_decrypt_ecb(&ctx, ciphertext, decrypted, padded_len);
    size_t unpadded_len = aes_unpad_pkcs7(decrypted, padded_len);
    
    assert(unpadded_len == msg_len);
    assert(memcmp(message, decrypted, msg_len) == 0);
    
    free(padded);
    free(ciphertext);
    free(decrypted);
    
    printf("✓ AES ECB mode test passed\n");
}

int main() {
    printf("=== AES Test Suite ===\n");
    test_aes_128();
    test_aes_ecb();
    printf("\nAll AES tests passed!\n");
    return 0;
}