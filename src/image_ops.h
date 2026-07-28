#ifndef IMAGE_OPS_H
#define IMAGE_OPS_H

/* Fills a rows x cols image (row-major) with a constant pixel value. */
void fill_image(int *image, int rows, int cols, int value);

/* Adds boost to every pixel of a rows x cols image (row-major). */
void boost_image(int *image, int rows, int cols, int boost);

/* Returns the pixel at (row, col) of a row-major image with cols columns. */
int image_pixel(const int *image, int cols, int row, int col);

#endif
