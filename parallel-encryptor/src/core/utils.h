#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

// Memory management
void* safe_malloc(size_t size);
void safe_free(void* ptr);

// Random number generation
void init_random();
uint32_t random_uint32();
uint64_t random_uint64();

// Bit manipulation
uint32_t rotate_left_32(uint32_t value, int shift);
uint32_t rotate_right_32(uint32_t value, int shift);
uint64_t rotate_left_64(uint64_t value, int shift);

// Hex conversion
void bytes_to_hex(const uint8_t* bytes, size_t len, char* hex);
void hex_to_bytes(const char* hex, uint8_t* bytes, size_t len);

// File I/O
int read_file(const char* filename, uint8_t** buffer, size_t* size);
int write_file(const char* filename, const uint8_t* buffer, size_t size);

// Timing
double get_time_ms();

#endif // UTILS_H