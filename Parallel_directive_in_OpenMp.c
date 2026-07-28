#include <stdio.h>
#include <omp.h>

#include "src/image_ops.h"

#define ROWS 100
#define COLS 100

int main() {
    int i, j;
    int image[ROWS][COLS];
    int intensity_boost = 10;

    fill_image(&image[0][0], ROWS, COLS, 100);
    boost_image(&image[0][0], ROWS, COLS, intensity_boost);

    printf("Processed Image Pixels (Partial):\n");
    for(i = 0; i < 5; i++) {
        for(j = 0; j < 5; j++) {
            printf("%d ", image_pixel(&image[0][0], COLS, i, j));
        }
        printf("\n");
    }

    return 0;
}
