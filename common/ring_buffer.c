#include "ring_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hpc_ring_init(hpc_ring_t *ring, int capacity, size_t elem_size) {
    ring->slots = malloc((size_t)capacity * elem_size);
    if (ring->slots == NULL) {
        fprintf(stderr, "Cannot allocate ring buffer\n");
        exit(EXIT_FAILURE);
    }
    ring->elem_size = elem_size;
    ring->capacity = capacity;
    ring->in = 0;
    ring->out = 0;
    sem_init(&ring->empty, 0, (unsigned int)capacity);
    sem_init(&ring->full, 0, 0);
    pthread_mutex_init(&ring->mutex, NULL);
}

void hpc_ring_destroy(hpc_ring_t *ring) {
    sem_destroy(&ring->empty);
    sem_destroy(&ring->full);
    pthread_mutex_destroy(&ring->mutex);
    free(ring->slots);
    ring->slots = NULL;
}

void hpc_ring_push(hpc_ring_t *ring, const void *src) {
    sem_wait(&ring->empty);
    pthread_mutex_lock(&ring->mutex);

    memcpy(ring->slots + (size_t)ring->in * ring->elem_size, src, ring->elem_size);
    ring->in = (ring->in + 1) % ring->capacity;

    pthread_mutex_unlock(&ring->mutex);
    sem_post(&ring->full);
}

void hpc_ring_pop(hpc_ring_t *ring, void *dst) {
    sem_wait(&ring->full);
    pthread_mutex_lock(&ring->mutex);

    memcpy(dst, ring->slots + (size_t)ring->out * ring->elem_size, ring->elem_size);
    ring->out = (ring->out + 1) % ring->capacity;

    pthread_mutex_unlock(&ring->mutex);
    sem_post(&ring->empty);
}
