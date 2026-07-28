#ifndef VECTOR_OPS_H
#define VECTOR_OPS_H

/* Fills vecA with 1..n and vecB with the constant 2.0. */
void init_vectors(double *vecA, double *vecB, int n);

/* Dot product of two n-element vectors, computed with an OpenMP reduction. */
double dot_product(const double *vecA, const double *vecB, int n, int thread_count);

#endif
