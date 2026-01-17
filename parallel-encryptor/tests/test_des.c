#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../src/core/des.h"
#include "../src/core/utils.h"

void test_des_basic() {
    printf("Testing DES basic encryption/decryption...\n");
    
    uint8_t key[8] = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    uint8_t plaintext[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    uint8_t ciphertext[8];
    uint8_t decrypted[8];
    
    DES_Context ctx;
    des_init(&ctx, key);
    
    des_encrypt_block(&ctx, plaintext, ciphertext);
    des_decrypt_block(&ctx, ciphertext, decrypted);
    
    assert(memcmp(plaintext, decrypted, 8) == 0);
    printf("✓ DES basic test passed\n");
}

void test_des_ecb() {
    printf("Testing DES ECB mode...\n");
    
    const char* message = "Test message for DES!";
    size_t msg_len = strlen(message);
    
    uint8_t key[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    
    // Pad message
    size_t buffer_size = ((msg_len / 8) + 1) * 8;
    uint8_t* padded = (uint8_t*)malloc(buffer_size);
    memcpy(padded, message, msg_len);
    size_t padded_len = des_pad_pkcs7(padded, msg_len, buffer_size);
    
    // Encrypt
    uint8_t* ciphertext = (uint8_t*)malloc(padded_len);
    DES_Context ctx;
    des_init(&ctx, key);
    des_encrypt_ecb(&ctx, padded, ciphertext, padded_len);
    
    // Decrypt
    uint8_t* decrypted = (uint8_t*)malloc(padded_len);
    des_decrypt_ecb(&ctx, ciphertext, decrypted, padded_len);
    size_t unpadded_len = des_unpad_pkcs7(decrypted, padded_len);
    
    assert(unpadded_len == msg_len);
    assert(memcmp(message, decrypted, msg_len) == 0);
    
    free(padded);
    free(ciphertext);
    free(decrypted);
    
    printf("✓ DES ECB mode test passed\n");
}

int main() {
    printf("=== DES Test Suite ===\n");
    test_des_basic();
    test_des_ecb();
    printf("\nAll DES tests passed!\n");
    return 0;
}