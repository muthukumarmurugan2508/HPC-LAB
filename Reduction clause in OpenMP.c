#include <stdio.h>
#include <omp.h>

#include "hpc_utils.h"

int main() {
    int i;
    double dot_product = 0.0;

    int n = hpc_prompt_int("Enter the size of the vectors: ");
    double vecA[n], vecB[n];
    int thread_count = hpc_prompt_int("Enter Thread Count: ");

    hpc_fill_vector_ramp(vecA, n, 1.0, 1.0);
    hpc_fill_vector_const(vecB, n, 2.0);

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
