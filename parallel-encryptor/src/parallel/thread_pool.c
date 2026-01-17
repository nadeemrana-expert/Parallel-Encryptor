#include "thread_pool.h"
#include "../core/utils.h"
#include <stdlib.h>
#include <unistd.h>

static void* worker_thread(void* arg) {
    ThreadPool* pool = (ThreadPool*)arg;
    
    while (1) {
        pthread_mutex_lock(&pool->queue_mutex);
        
        // Wait for tasks or shutdown signal
        while (pool->queue_size == 0 && !pool->shutdown) {
            pthread_cond_wait(&pool->queue_cond, &pool->queue_mutex);
        }
        
        if (pool->shutdown && pool->queue_size == 0) {
            pthread_mutex_unlock(&pool->queue_mutex);
            pthread_exit(NULL);
        }
        
        // Get task from queue
        Task task = pool->task_queue[pool->queue_front];
        pool->queue_front = (pool->queue_front + 1) % MAX_QUEUE_SIZE;
        pool->queue_size--;
        
        pthread_mutex_unlock(&pool->queue_mutex);
        
        // Execute task
        task.function(task.argument);
    }
    
    return NULL;
}

ThreadPool* thread_pool_create(int num_threads) {
    if (num_threads <= 0 || num_threads > MAX_THREADS) {
        num_threads = 4; // Default
    }
    
    ThreadPool* pool = (ThreadPool*)safe_malloc(sizeof(ThreadPool));
    pool->num_threads = num_threads;
    pool->queue_front = 0;
    pool->queue_rear = 0;
    pool->queue_size = 0;
    pool->shutdown = 0;
    
    pthread_mutex_init(&pool->queue_mutex, NULL);
    pthread_cond_init(&pool->queue_cond, NULL);
    
    // Create worker threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&pool->threads[i], NULL, worker_thread, pool);
    }
    
    return pool;
}

int thread_pool_add_task(ThreadPool* pool, task_function_t function, void* argument) {
    pthread_mutex_lock(&pool->queue_mutex);
    
    if (pool->queue_size >= MAX_QUEUE_SIZE) {
        pthread_mutex_unlock(&pool->queue_mutex);
        return -1; // Queue full
    }
    
    pool->task_queue[pool->queue_rear].function = function;
    pool->task_queue[pool->queue_rear].argument = argument;
    pool->queue_rear = (pool->queue_rear + 1) % MAX_QUEUE_SIZE;
    pool->queue_size++;
    
    pthread_cond_signal(&pool->queue_cond);
    pthread_mutex_unlock(&pool->queue_mutex);
    
    return 0;
}

void thread_pool_wait(ThreadPool* pool) {
    while (1) {
        pthread_mutex_lock(&pool->queue_mutex);
        int size = pool->queue_size;
        pthread_mutex_unlock(&pool->queue_mutex);
        
        if (size == 0) break;
        usleep(1000); // Sleep 1ms
    }
}

void thread_pool_destroy(ThreadPool* pool) {
    pthread_mutex_lock(&pool->queue_mutex);
    pool->shutdown = 1;
    pthread_cond_broadcast(&pool->queue_cond);
    pthread_mutex_unlock(&pool->queue_mutex);
    
    // Join all threads
    for (int i = 0; i < pool->num_threads; i++) {
        pthread_join(pool->threads[i], NULL);
    }
    
    pthread_mutex_destroy(&pool->queue_mutex);
    pthread_cond_destroy(&pool->queue_cond);
    
    safe_free(pool);
}