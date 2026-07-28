#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n, i, thread_count;
    double dot_product = 0.0;
    printf("Enter the size of the vectors: ");
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Error: failed to read the vector size.\n");
        return EXIT_FAILURE;
    }
    if (n <= 0) {
        fprintf(stderr, "Error: vector size must be positive (got %d).\n", n);
        return EXIT_FAILURE;
    }
    double vecA[n], vecB[n];
    printf("Enter Thread Count: ");
    if (scanf("%d", &thread_count) != 1) {
        fprintf(stderr, "Error: failed to read the thread count.\n");
        return EXIT_FAILURE;
    }
    if (thread_count <= 0) {
        fprintf(stderr, "Error: thread count must be positive (got %d).\n", thread_count);
        return EXIT_FAILURE;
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

    return 0;
}
