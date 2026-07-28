#include "image_ops.h"

void fill_image(int *image, int rows, int cols, int value) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            image[i * cols + j] = value;
        }
    }
}

void boost_image(int *image, int rows, int cols, int boost) {
    #pragma omp parallel for collapse(2) num_threads(4)
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            image[i * cols + j] += boost;
        }
    }
}

int image_pixel(const int *image, int cols, int row, int col) {
    return image[row * cols + col];
}
