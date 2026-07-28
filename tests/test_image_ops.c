#include "../src/image_ops.h"
#include "test_util.h"

static void test_fill_image(void) {
    int img[2 * 3];
    fill_image(img, 2, 3, 100);
    for (int i = 0; i < 6; i++) {
        CHECK_INT(img[i], 100);
    }
}

static void test_boost_image(void) {
    int img[3 * 4];
    fill_image(img, 3, 4, 100);
    boost_image(img, 3, 4, 10);
    for (int i = 0; i < 12; i++) {
        CHECK_INT(img[i], 110);
    }
}

static void test_boost_image_is_additive(void) {
    int img[2 * 2];
    fill_image(img, 2, 2, 0);
    boost_image(img, 2, 2, 5);
    boost_image(img, 2, 2, -3);
    for (int i = 0; i < 4; i++) {
        CHECK_INT(img[i], 2);
    }
}

static void test_boost_image_empty(void) {
    int img[1] = {7};
    boost_image(img, 0, 0, 10);
    CHECK_INT(img[0], 7);
}

static void test_image_pixel_indexing(void) {
    int img[2 * 3] = {0, 1, 2, 3, 4, 5};
    CHECK_INT(image_pixel(img, 3, 0, 0), 0);
    CHECK_INT(image_pixel(img, 3, 0, 2), 2);
    CHECK_INT(image_pixel(img, 3, 1, 0), 3);
    CHECK_INT(image_pixel(img, 3, 1, 2), 5);
}

static void test_boost_does_not_overrun(void) {
    int img[2 * 2 + 1];
    fill_image(img, 2, 2, 1);
    img[4] = 42;
    boost_image(img, 2, 2, 10);
    CHECK_INT(img[4], 42);
}

int main(void) {
    test_fill_image();
    test_boost_image();
    test_boost_image_is_additive();
    test_boost_image_empty();
    test_image_pixel_indexing();
    test_boost_does_not_overrun();
    return TEST_REPORT();
}
