#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <pthread.h>
#include <semaphore.h>
#include <stddef.h>

/* Bounded producer/consumer queue of fixed-size elements, guarded by two
   counting semaphores plus a mutex. Elements are copied in and out. */
typedef struct {
    unsigned char *slots;
    size_t elem_size;
    int capacity;
    int in;
    int out;
    sem_t empty;
    sem_t full;
    pthread_mutex_t mutex;
} hpc_ring_t;

void hpc_ring_init(hpc_ring_t *ring, int capacity, size_t elem_size);
void hpc_ring_destroy(hpc_ring_t *ring);

/* Block until a slot is free, then copy elem_size bytes from src. */
void hpc_ring_push(hpc_ring_t *ring, const void *src);

/* Block until an element is available, then copy elem_size bytes into dst. */
void hpc_ring_pop(hpc_ring_t *ring, void *dst);

#endif /* RING_BUFFER_H */
