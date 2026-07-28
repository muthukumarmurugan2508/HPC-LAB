#ifndef HPC_UTILS_H
#define HPC_UTILS_H

#include <stdio.h>

/* Prompt on stdout and read a single int from stdin. Exits on bad input. */
int hpc_prompt_int(const char *prompt);

/* fopen() that exits with a message instead of returning NULL. */
FILE *hpc_xfopen(const char *path, const char *mode);

/* Fill every element of an int matrix with the same value. */
void hpc_fill_matrix_int(int *matrix, int rows, int cols, int value);

/* Print the top-left rows x cols corner of an int matrix. */
void hpc_print_matrix_int(const int *matrix, int stride, int rows, int cols);

/* Fill a double vector with base + i * step. */
void hpc_fill_vector_ramp(double *vec, int n, double base, double step);

/* Fill a double vector with a constant. */
void hpc_fill_vector_const(double *vec, int n, double value);

#endif /* HPC_UTILS_H */
