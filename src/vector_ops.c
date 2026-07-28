#include "vector_ops.h"

void init_vectors(double *vecA, double *vecB, int n) {
    for (int i = 0; i < n; i++) {
        vecA[i] = i + 1.0;
        vecB[i] = 2.0;
    }
}

double dot_product(const double *vecA, const double *vecB, int n, int thread_count) {
    double sum = 0.0;
    if (thread_count < 1) thread_count = 1;
    #pragma omp parallel for num_threads(thread_count) reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += vecA[i] * vecB[i];
    }
    return sum;
}
