#include "../src/vector_ops.h"
#include "test_util.h"

static void test_init_vectors(void) {
    double a[4], b[4];
    init_vectors(a, b, 4);
    for (int i = 0; i < 4; i++) {
        CHECK_DOUBLE(a[i], i + 1.0, 1e-9);
        CHECK_DOUBLE(b[i], 2.0, 1e-9);
    }
}

static void test_dot_product_known_values(void) {
    double a[3] = {1.0, 2.0, 3.0};
    double b[3] = {4.0, 5.0, 6.0};
    CHECK_DOUBLE(dot_product(a, b, 3, 2), 32.0, 1e-9);
}

/* Sum of 2*(1..n) == n*(n+1) for the vectors built by init_vectors. */
static void test_dot_product_matches_closed_form(void) {
    double a[50], b[50];
    init_vectors(a, b, 50);
    CHECK_DOUBLE(dot_product(a, b, 50, 4), 50.0 * 51.0, 1e-9);
}

static void test_dot_product_thread_count_invariance(void) {
    double a[100], b[100];
    init_vectors(a, b, 100);
    double expected = dot_product(a, b, 100, 1);
    for (int threads = 2; threads <= 8; threads++) {
        CHECK_DOUBLE(dot_product(a, b, 100, threads), expected, 1e-9);
    }
}

static void test_dot_product_invalid_thread_count(void) {
    double a[3] = {1.0, 1.0, 1.0};
    double b[3] = {2.0, 2.0, 2.0};
    CHECK_DOUBLE(dot_product(a, b, 3, 0), 6.0, 1e-9);
    CHECK_DOUBLE(dot_product(a, b, 3, -5), 6.0, 1e-9);
}

static void test_dot_product_empty_vector(void) {
    double a[1] = {1.0};
    double b[1] = {1.0};
    CHECK_DOUBLE(dot_product(a, b, 0, 4), 0.0, 1e-9);
}

static void test_dot_product_negative_values(void) {
    double a[3] = {-1.0, 2.0, -3.0};
    double b[3] = {4.0, -5.0, 6.0};
    CHECK_DOUBLE(dot_product(a, b, 3, 3), -32.0, 1e-9);
}

int main(void) {
    test_init_vectors();
    test_dot_product_known_values();
    test_dot_product_matches_closed_form();
    test_dot_product_thread_count_invariance();
    test_dot_product_invalid_thread_count();
    test_dot_product_empty_vector();
    test_dot_product_negative_values();
    return TEST_REPORT();
}
