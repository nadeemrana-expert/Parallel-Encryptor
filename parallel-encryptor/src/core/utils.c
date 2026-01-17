#include "utils.h"
#include <time.h>
#include <sys/time.h>

void* safe_malloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr && size > 0) {
        fprintf(stderr, "Fatal: Memory allocation failed for %zu bytes\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void safe_free(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}

void init_random() {
    srand((unsigned int)time(NULL));
}

uint32_t random_uint32() {
    return ((uint32_t)rand() << 16) | ((uint32_t)rand() & 0xFFFF);
}

uint64_t random_uint64() {
    return ((uint64_t)random_uint32() << 32) | (uint64_t)random_uint32();
}

uint32_t rotate_left_32(uint32_t value, int shift) {
    return (value << shift) | (value >> (32 - shift));
}

uint32_t rotate_right_32(uint32_t value, int shift) {
    return (value >> shift) | (value << (32 - shift));
}

uint64_t rotate_left_64(uint64_t value, int shift) {
    return (value << shift) | (value >> (64 - shift));
}

void bytes_to_hex(const uint8_t* bytes, size_t len, char* hex) {
    const char hex_chars[] = "0123456789abcdef";
    for (size_t i = 0; i < len; i++) {
        hex[i * 2] = hex_chars[(bytes[i] >> 4) & 0x0F];
        hex[i * 2 + 1] = hex_chars[bytes[i] & 0x0F];
    }
    hex[len * 2] = '\0';
}

void hex_to_bytes(const char* hex, uint8_t* bytes, size_t len) {
    for (size_t i = 0; i < len; i++) {
        char high = hex[i * 2];
        char low = hex[i * 2 + 1];
        
        uint8_t h = (high >= 'a') ? (high - 'a' + 10) : (high - '0');
        uint8_t l = (low >= 'a') ? (low - 'a' + 10) : (low - '0');
        
        bytes[i] = (h << 4) | l;
    }
}

int read_file(const char* filename, uint8_t** buffer, size_t* size) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return -1;
    }
    
    fseek(file, 0, SEEK_END);
    *size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    *buffer = (uint8_t*)safe_malloc(*size);
    size_t read = fread(*buffer, 1, *size, file);
    fclose(file);
    
    return (read == *size) ? 0 : -1;
}

int write_file(const char* filename, const uint8_t* buffer, size_t size) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        return -1;
    }
    
    size_t written = fwrite(buffer, 1, size, file);
    fclose(file);
    
    return (written == size) ? 0 : -1;
}

double get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000.0) + (tv.tv_usec / 1000.0);
}