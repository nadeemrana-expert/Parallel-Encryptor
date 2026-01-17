#include "des.h"
#include "utils.h"
#include <string.h>

// Initial Permutation (IP)
static const int IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9,  1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

// Final Permutation (FP)
static const int FP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41, 9,  49, 17, 57, 25
};

// Expansion (E)
static const int E[48] = {
    32, 1,  2,  3,  4,  5,
    4,  5,  6,  7,  8,  9,
    8,  9,  10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32, 1
};

// Permutation (P)
static const int P[32] = {
    16, 7,  20, 21,
    29, 12, 28, 17,
    1,  15, 23, 26,
    5,  18, 31, 10,
    2,  8,  24, 14,
    32, 27, 3,  9,
    19, 13, 30, 6,
    22, 11, 4,  25
};

// Permuted Choice 1 (PC1)
static const int PC1[56] = {
    57, 49, 41, 33, 25, 17, 9,
    1,  58, 50, 42, 34, 26, 18,
    10, 2,  59, 51, 43, 35, 27,
    19, 11, 3,  60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7,  62, 54, 46, 38, 30, 22,
    14, 6,  61, 53, 45, 37, 29,
    21, 13, 5,  28, 20, 12, 4
};

// Permuted Choice 2 (PC2)
static const int PC2[48] = {
    14, 17, 11, 24, 1,  5,
    3,  28, 15, 6,  21, 10,
    23, 19, 12, 4,  26, 8,
    16, 7,  27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

// S-Boxes
static const int S[8][4][16] = {
    // S1
    {
        {14, 4,  13, 1,  2,  15, 11, 8,  3,  10, 6,  12, 5,  9,  0,  7},
        {0,  15, 7,  4,  14, 2,  13, 1,  10, 6,  12, 11, 9,  5,  3,  8},
        {4,  1,  14, 8,  13, 6,  2,  11, 15, 12, 9,  7,  3,  10, 5,  0},
        {15, 12, 8,  2,  4,  9,  1,  7,  5,  11, 3,  14, 10, 0,  6,  13}
    },
    // S2
    {
        {15, 1,  8,  14, 6,  11, 3,  4,  9,  7,  2,  13, 12, 0,  5,  10},
        {3,  13, 4,  7,  15, 2,  8,  14, 12, 0,  1,  10, 6,  9,  11, 5},
        {0,  14, 7,  11, 10, 4,  13, 1,  5,  8,  12, 6,  9,  3,  2,  15},
        {13, 8,  10, 1,  3,  15, 4,  2,  11, 6,  7,  12, 0,  5,  14, 9}
    },
    // S3
    {
        {10, 0,  9,  14, 6,  3,  15, 5,  1,  13, 12, 7,  11, 4,  2,  8},
        {13, 7,  0,  9,  3,  4,  6,  10, 2,  8,  5,  14, 12, 11, 15, 1},
        {13, 6,  4,  9,  8,  15, 3,  0,  11, 1,  2,  12, 5,  10, 14, 7},
        {1,  10, 13, 0,  6,  9,  8,  7,  4,  15, 14, 3,  11, 5,  2,  12}
    },
    // S4
    {
        {7,  13, 14, 3,  0,  6,  9,  10, 1,  2,  8,  5,  11, 12, 4,  15},
        {13, 8,  11, 5,  6,  15, 0,  3,  4,  7,  2,  12, 1,  10, 14, 9},
        {10, 6,  9,  0,  12, 11, 7,  13, 15, 1,  3,  14, 5,  2,  8,  4},
        {3,  15, 0,  6,  10, 1,  13, 8,  9,  4,  5,  11, 12, 7,  2,  14}
    },
    // S5
    {
        {2,  12, 4,  1,  7,  10, 11, 6,  8,  5,  3,  15, 13, 0,  14, 9},
        {14, 11, 2,  12, 4,  7,  13, 1,  5,  0,  15, 10, 3,  9,  8,  6},
        {4,  2,  1,  11, 10, 13, 7,  8,  15, 9,  12, 5,  6,  3,  0,  14},
        {11, 8,  12, 7,  1,  14, 2,  13, 6,  15, 0,  9,  10, 4,  5,  3}
    },
    // S6
    {
        {12, 1,  10, 15, 9,  2,  6,  8,  0,  13, 3,  4,  14, 7,  5,  11},
        {10, 15, 4,  2,  7,  12, 9,  5,  6,  1,  13, 14, 0,  11, 3,  8},
        {9,  14, 15, 5,  2,  8,  12, 3,  7,  0,  4,  10, 1,  13, 11, 6},
        {4,  3,  2,  12, 9,  5,  15, 10, 11, 14, 1,  7,  6,  0,  8,  13}
    },
    // S7
    {
        {4,  11, 2,  14, 15, 0,  8,  13, 3,  12, 9,  7,  5,  10, 6,  1},
        {13, 0,  11, 7,  4,  9,  1,  10, 14, 3,  5,  12, 2,  15, 8,  6},
        {1,  4,  11, 13, 12, 3,  7,  14, 10, 15, 6,  8,  0,  5,  9,  2},
        {6,  11, 13, 8,  1,  4,  10, 7,  9,  5,  0,  15, 14, 2,  3,  12}
    },
    // S8
    {
        {13, 2,  8,  4,  6,  15, 11, 1,  10, 9,  3,  14, 5,  0,  12, 7},
        {1,  15, 13, 8,  10, 3,  7,  4,  12, 5,  6,  11, 0,  14, 9,  2},
        {7,  11, 4,  1,  9,  12, 14, 2,  0,  6,  10, 13, 15, 3,  5,  8},
        {2,  1,  14, 7,  4,  10, 8,  13, 15, 12, 9,  0,  3,  5,  6,  11}
    }
};

// Left shift schedule
static const int shifts[16] = {
    1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1
};

// Helper function to perform permutation
static uint64_t permute(uint64_t input, const int* table, int n) {
    uint64_t output = 0;
    for (int i = 0; i < n; i++) {
        int bit_pos = table[i] - 1;
        uint64_t bit = (input >> (63 - bit_pos)) & 1;
        output |= (bit << (n - 1 - i));
    }
    return output;
}

// Helper function to perform left rotation
static uint32_t left_rotate_28(uint32_t value, int shift) {
    value &= 0x0FFFFFFF; // Ensure 28 bits
    return ((value << shift) | (value >> (28 - shift))) & 0x0FFFFFFF;
}

// Feistel function
static uint32_t feistel(uint32_t right, uint64_t subkey) {
    // Expansion
    uint64_t expanded = 0;
    for (int i = 0; i < 48; i++) {
        int bit_pos = E[i] - 1;
        uint64_t bit = (right >> (31 - bit_pos)) & 1;
        expanded |= (bit << (47 - i));
    }
    
    // XOR with subkey
    expanded ^= subkey;
    
    // S-box substitution
    uint32_t output = 0;
    for (int i = 0; i < 8; i++) {
        int chunk = (expanded >> (42 - i * 6)) & 0x3F;
        int row = ((chunk & 0x20) >> 4) | (chunk & 0x01);
        int col = (chunk >> 1) & 0x0F;
        int val = S[i][row][col];
        output |= (val << (28 - i * 4));
    }
    
    // Permutation
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        int bit_pos = P[i] - 1;
        uint32_t bit = (output >> (31 - bit_pos)) & 1;
        result |= (bit << (31 - i));
    }
    
    return result;
}

void des_init(DES_Context* ctx, const uint8_t* key) {
    // Convert key to 64-bit integer
    uint64_t key_64 = 0;
    for (int i = 0; i < 8; i++) {
        key_64 |= ((uint64_t)key[i] << (56 - i * 8));
    }
    
    // PC1 permutation
    uint64_t permuted_key = 0;
    for (int i = 0; i < 56; i++) {
        int bit_pos = PC1[i] - 1;
        uint64_t bit = (key_64 >> (63 - bit_pos)) & 1;
        permuted_key |= (bit << (55 - i));
    }
    
    // Split into C and D
    uint32_t C = (permuted_key >> 28) & 0x0FFFFFFF;
    uint32_t D = permuted_key & 0x0FFFFFFF;
    
    // Generate subkeys
    for (int round = 0; round < 16; round++) {
        C = left_rotate_28(C, shifts[round]);
        D = left_rotate_28(D, shifts[round]);
        
        uint64_t CD = ((uint64_t)C << 28) | D;
        
        // PC2 permutation
        uint64_t subkey = 0;
        for (int i = 0; i < 48; i++) {
            int bit_pos = PC2[i] - 1;
            uint64_t bit = (CD >> (55 - bit_pos)) & 1;
            subkey |= (bit << (47 - i));
        }
        
        ctx->subkeys[round] = subkey;
    }
}

void des_encrypt_block(const DES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext) {
    // Convert plaintext to 64-bit integer
    uint64_t block = 0;
    for (int i = 0; i < 8; i++) {
        block |= ((uint64_t)plaintext[i] << (56 - i * 8));
    }
    
    // Initial permutation
    block = permute(block, IP, 64);
    
    // Split into left and right
    uint32_t left = (block >> 32) & 0xFFFFFFFF;
    uint32_t right = block & 0xFFFFFFFF;
    
    // 16 rounds
    for (int round = 0; round < 16; round++) {
        uint32_t temp = right;
        right = left ^ feistel(right, ctx->subkeys[round]);
        left = temp;
    }
    
    // Combine (swap left and right)
    block = ((uint64_t)right << 32) | left;
    
    // Final permutation
    block = permute(block, FP, 64);
    
    // Convert back to bytes
    for (int i = 0; i < 8; i++) {
        ciphertext[i] = (block >> (56 - i * 8)) & 0xFF;
    }
}

void des_decrypt_block(const DES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext) {
    // Convert ciphertext to 64-bit integer
    uint64_t block = 0;
    for (int i = 0; i < 8; i++) {
        block |= ((uint64_t)ciphertext[i] << (56 - i * 8));
    }
    
    // Initial permutation
    block = permute(block, IP, 64);
    
    // Split into left and right
    uint32_t left = (block >> 32) & 0xFFFFFFFF;
    uint32_t right = block & 0xFFFFFFFF;
    
    // 16 rounds (reverse order)
    for (int round = 15; round >= 0; round--) {
        uint32_t temp = right;
        right = left ^ feistel(right, ctx->subkeys[round]);
        left = temp;
    }
    
    // Combine (swap left and right)
    block = ((uint64_t)right << 32) | left;
    
    // Final permutation
    block = permute(block, FP, 64);
    
    // Convert back to bytes
    for (int i = 0; i < 8; i++) {
        plaintext[i] = (block >> (56 - i * 8)) & 0xFF;
    }
}

void des_encrypt_ecb(const DES_Context* ctx, const uint8_t* plaintext, uint8_t* ciphertext, size_t length) {
    for (size_t i = 0; i < length; i += DES_BLOCK_SIZE) {
        des_encrypt_block(ctx, plaintext + i, ciphertext + i);
    }
}

void des_decrypt_ecb(const DES_Context* ctx, const uint8_t* ciphertext, uint8_t* plaintext, size_t length) {
    for (size_t i = 0; i < length; i += DES_BLOCK_SIZE) {
        des_decrypt_block(ctx, ciphertext + i, plaintext + i);
    }
}

size_t des_pad_pkcs7(uint8_t* data, size_t data_len, size_t buffer_size) {
    size_t padding = DES_BLOCK_SIZE - (data_len % DES_BLOCK_SIZE);
    if (data_len + padding > buffer_size) {
        return 0; // Buffer too small
    }
    
    for (size_t i = 0; i < padding; i++) {
        data[data_len + i] = (uint8_t)padding;
    }
    
    return data_len + padding;
}

size_t des_unpad_pkcs7(const uint8_t* data, size_t data_len) {
    if (data_len == 0) return 0;
    
    uint8_t padding = data[data_len - 1];
    if (padding > DES_BLOCK_SIZE || padding == 0) {
        return data_len; // Invalid padding
    }
    
    // Verify padding
    for (size_t i = data_len - padding; i < data_len; i++) {
        if (data[i] != padding) {
            return data_len; // Invalid padding
        }
    }
    
    return data_len - padding;
}