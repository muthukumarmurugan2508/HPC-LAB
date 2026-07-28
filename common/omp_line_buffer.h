#ifndef OMP_LINE_BUFFER_H
#define OMP_LINE_BUFFER_H

#include <omp.h>

#define HPC_LINE_MAX 100

/* Bounded stack of text lines guarded by a single OpenMP lock. */
typedef struct {
    char (*lines)[HPC_LINE_MAX];
    int capacity;
    int count;
    omp_lock_t lock;
} hpc_line_buffer_t;

void hpc_line_buffer_init(hpc_line_buffer_t *buf, int capacity);
void hpc_line_buffer_destroy(hpc_line_buffer_t *buf);

/* Spin until there is room, then store a copy of line. */
void hpc_line_buffer_push(hpc_line_buffer_t *buf, const char *line);

/* Copy the most recent line into dst and return 1, or return 0 if empty. */
int hpc_line_buffer_try_pop(hpc_line_buffer_t *buf, char *dst);

#endif /* OMP_LINE_BUFFER_H */
