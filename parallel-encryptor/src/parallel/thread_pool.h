#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>
#include <stddef.h>

#define MAX_THREADS 32
#define MAX_QUEUE_SIZE 1024

typedef void (*task_function_t)(void* arg);

typedef struct {
    task_function_t function;
    void* argument;
} Task;

typedef struct {
    pthread_t threads[MAX_THREADS];
    Task task_queue[MAX_QUEUE_SIZE];
    int queue_front;
    int queue_rear;
    int queue_size;
    int num_threads;
    int shutdown;
    pthread_mutex_t queue_mutex;
    pthread_cond_t queue_cond;
} ThreadPool;

// Thread pool management
ThreadPool* thread_pool_create(int num_threads);
int thread_pool_add_task(ThreadPool* pool, task_function_t function, void* argument);
void thread_pool_wait(ThreadPool* pool);
void thread_pool_destroy(ThreadPool* pool);

#endif // THREAD_POOL_H
