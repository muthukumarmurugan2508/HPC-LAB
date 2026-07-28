#include "hpc_utils.h"

#include <stdlib.h>

int hpc_prompt_int(const char *prompt) {
    int value;
    printf("%s", prompt);
    if (scanf("%d", &value) != 1) {
        fprintf(stderr, "Invalid integer input\n");
        exit(EXIT_FAILURE);
    }
    return value;
}

FILE *hpc_xfopen(const char *path, const char *mode) {
    FILE *fp = fopen(path, mode);
    if (fp == NULL) {
        fprintf(stderr, "Cannot open %s\n", path);
        exit(EXIT_FAILURE);
    }
    return fp;
}

void hpc_fill_matrix_int(int *matrix, int rows, int cols, int value) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i * cols + j] = value;
        }
    }
}

void hpc_print_matrix_int(const int *matrix, int stride, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i * stride + j]);
        }
        printf("\n");
    }
}

void hpc_fill_vector_ramp(double *vec, int n, double base, double step) {
    for (int i = 0; i < n; i++) {
        vec[i] = base + i * step;
    }
}

void hpc_fill_vector_const(double *vec, int n, double value) {
    for (int i = 0; i < n; i++) {
        vec[i] = value;
    }
}
