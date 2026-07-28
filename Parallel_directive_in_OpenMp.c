#include <stdio.h>
#include <omp.h>

#include "hpc_utils.h"

#define ROWS 100
#define COLS 100

int main() {
    int i, j;
    int image[ROWS][COLS];
    int intensity_boost = 10;

    hpc_fill_matrix_int(&image[0][0], ROWS, COLS, 100);

    #pragma omp parallel for collapse(2) num_threads(4)
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            image[i][j] = image[i][j] + intensity_boost;
        }
    }

    printf("Processed Image Pixels (Partial):\n");
    hpc_print_matrix_int(&image[0][0], COLS, 5, 5);

    return 0;
}
