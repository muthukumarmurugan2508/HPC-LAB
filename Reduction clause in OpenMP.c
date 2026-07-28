#include <stdio.h>
#include <omp.h>

#include "src/vector_ops.h"

int main() {
    int n, i, thread_count;
    printf("Enter the size of the vectors: ");
    scanf("%d", &n);
    double vecA[n], vecB[n];
    printf("Enter Thread Count: ");
    scanf("%d", &thread_count);
    init_vectors(vecA, vecB, n);

    printf("\nStep 1: Calculating individual products and summing them up...\n");
    #pragma omp parallel for num_threads(thread_count)
    for(i = 0; i < n; i++) {
        double prod = vecA[i] * vecB[i];
        #pragma omp critical
        {
            printf("Thread %d: vecA[%d](%.2f) * vecB[%d](%.2f) = %.2f\n",
                    omp_get_thread_num(), i, vecA[i], i, vecB[i], prod);
        }
    }

    double dot = dot_product(vecA, vecB, n, thread_count);
    printf("\nStep 2: Final Result\n");
    printf("The Dot Product is: %.2f\n", dot);

    return 0;
}
