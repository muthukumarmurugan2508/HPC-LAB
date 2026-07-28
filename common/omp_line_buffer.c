#include "omp_line_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hpc_line_buffer_init(hpc_line_buffer_t *buf, int capacity) {
    buf->lines = malloc((size_t)capacity * HPC_LINE_MAX);
    if (buf->lines == NULL) {
        fprintf(stderr, "Cannot allocate line buffer\n");
        exit(EXIT_FAILURE);
    }
    buf->capacity = capacity;
    buf->count = 0;
    omp_init_lock(&buf->lock);
}

void hpc_line_buffer_destroy(hpc_line_buffer_t *buf) {
    omp_destroy_lock(&buf->lock);
    free(buf->lines);
    buf->lines = NULL;
}

void hpc_line_buffer_push(hpc_line_buffer_t *buf, const char *line) {
    int inserted = 0;
    while (!inserted) {
        omp_set_lock(&buf->lock);
        if (buf->count < buf->capacity) {
            strcpy(buf->lines[buf->count], line);
            buf->count++;
            inserted = 1;
        }
        omp_unset_lock(&buf->lock);
    }
}

int hpc_line_buffer_try_pop(hpc_line_buffer_t *buf, char *dst) {
    int taken = 0;
    omp_set_lock(&buf->lock);
    if (buf->count > 0) {
        buf->count--;
        strcpy(dst, buf->lines[buf->count]);
        taken = 1;
    }
    omp_unset_lock(&buf->lock);
    return taken;
}
