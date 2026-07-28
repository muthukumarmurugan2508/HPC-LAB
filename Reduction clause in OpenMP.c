#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX_VECTOR_SIZE 1000000
#define MAX_THREAD_COUNT 256

int main() {
    int n, i, thread_count;
    double dot_product = 0.0;
    printf("Enter the size of the vectors: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_VECTOR_SIZE) {
        fprintf(stderr, "Vector size must be between 1 and %d.\n", MAX_VECTOR_SIZE);
        return 1;
    }
    printf("Enter Thread Count: ");
    if (scanf("%d", &thread_count) != 1 || thread_count <= 0 || thread_count > MAX_THREAD_COUNT) {
        fprintf(stderr, "Thread count must be between 1 and %d.\n", MAX_THREAD_COUNT);
        return 1;
    }
    double *vecA = malloc((size_t)n * sizeof(double));
    double *vecB = malloc((size_t)n * sizeof(double));
    if (vecA == NULL || vecB == NULL) {
        fprintf(stderr, "Allocation failed.\n");
        free(vecA);
        free(vecB);
        return 1;
    }
    for(i = 0; i < n; i++) {
        vecA[i] = i + 1.0; 
        vecB[i] = 2.0;     
    }

    printf("\nStep 1: Calculating individual products and summing them up...\n");
    #pragma omp parallel for num_threads(thread_count) reduction(+:dot_product)
    for(i = 0; i < n; i++) {
        double prod = vecA[i] * vecB[i];
        #pragma omp critical
        {
            printf("Thread %d: vecA[%d](%.2f) * vecB[%d](%.2f) = %.2f\n", 
                    omp_get_thread_num(), i, vecA[i], i, vecB[i], prod);
        }

        dot_product += prod;
    }
    printf("\nStep 2: Final Result\n");
    printf("The Dot Product is: %.2f\n", dot_product);

    free(vecA);
    free(vecB);
    return 0;
}
