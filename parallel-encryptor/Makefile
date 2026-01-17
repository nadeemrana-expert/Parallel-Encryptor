# Makefile for Parallel Encryptor

CC = gcc
MPICC = mpicc
CFLAGS = -Wall -Wextra -O3 -I./src
LDFLAGS = -lpthread -lgmp -lm

# Source files
CORE_SRC = src/core/utils.c src/core/aes.c src/core/des.c src/core/rsa.c
PARALLEL_SRC = src/parallel/thread_pool.c src/parallel/mpi_controller.c
MAIN_SRC = src/main.c

# Object files
CORE_OBJ = $(CORE_SRC:.c=.o)
PARALLEL_OBJ = $(PARALLEL_SRC:.c=.o)
MAIN_OBJ = $(MAIN_SRC:.c=.o)

# Targets
all: encryptor tests

encryptor: $(CORE_OBJ) $(PARALLEL_OBJ) $(MAIN_OBJ)
	$(MPICC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

tests: test_aes test_des test_rsa

test_aes: tests/test_aes.c $(CORE_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test_des: tests/test_des.c $(CORE_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test_rsa: tests/test_rsa.c $(CORE_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(MPICC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(CORE_OBJ) $(PARALLEL_OBJ) $(MAIN_OBJ)
	rm -f encryptor test_aes test_des test_rsa
	rm -f src/wasm/*.o
	rm -f frontend/wwwroot/wasm/*.wasm frontend/wwwroot/wasm/*.js

.PHONY: all tests clean