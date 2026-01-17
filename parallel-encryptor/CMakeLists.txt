cmake_minimum_required(VERSION 3.10)
project(ParallelEncryptor C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O3")

# Find packages
find_package(MPI REQUIRED)
find_package(Threads REQUIRED)

# Find GMP library
find_library(GMP_LIBRARY gmp)
if(NOT GMP_LIBRARY)
    message(FATAL_ERROR "GMP library not found")
endif()

# Include directories
include_directories(
    ${MPI_INCLUDE_PATH}
    src
)

# Source files
set(CORE_SOURCES
    src/core/utils.c
    src/core/aes.c
    src/core/des.c
    src/core/rsa.c
)

set(PARALLEL_SOURCES
    src/parallel/thread_pool.c
    src/parallel/mpi_controller.c
)

# Main executable
add_executable(encryptor
    src/main.c
    ${CORE_SOURCES}
    ${PARALLEL_SOURCES}
)

target_link_libraries(encryptor
    ${MPI_LIBRARIES}
    ${CMAKE_THREAD_LIBS_INIT}
    ${GMP_LIBRARY}
    m
)

if(MPI_COMPILE_FLAGS)
    set_target_properties(encryptor PROPERTIES
        COMPILE_FLAGS "${MPI_COMPILE_FLAGS}")
endif()

if(MPI_LINK_FLAGS)
    set_target_properties(encryptor PROPERTIES
        LINK_FLAGS "${MPI_LINK_FLAGS}")
endif()

# Tests
add_executable(test_aes tests/test_aes.c ${CORE_SOURCES})
target_link_libraries(test_aes m ${GMP_LIBRARY})

add_executable(test_des tests/test_des.c ${CORE_SOURCES})
target_link_libraries(test_des m ${GMP_LIBRARY})

add_executable(test_rsa tests/test_rsa.c ${CORE_SOURCES})
target_link_libraries(test_rsa m ${GMP_LIBRARY})