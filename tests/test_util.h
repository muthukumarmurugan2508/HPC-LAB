#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <stdio.h>
#include <string.h>

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(cond) do { \
    tests_run++; \
    if (!(cond)) { \
        tests_failed++; \
        printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define CHECK_INT(actual, expected) do { \
    tests_run++; \
    long long a_ = (long long)(actual), e_ = (long long)(expected); \
    if (a_ != e_) { \
        tests_failed++; \
        printf("FAIL %s:%d: %s == %lld, expected %lld\n", __FILE__, __LINE__, #actual, a_, e_); \
    } \
} while (0)

#define CHECK_STR(actual, expected) do { \
    tests_run++; \
    if (strcmp((actual), (expected)) != 0) { \
        tests_failed++; \
        printf("FAIL %s:%d: %s == \"%s\", expected \"%s\"\n", \
               __FILE__, __LINE__, #actual, (actual), (expected)); \
    } \
} while (0)

#define CHECK_DOUBLE(actual, expected, eps) do { \
    tests_run++; \
    double a_ = (actual), e_ = (expected); \
    double d_ = a_ - e_; \
    if (d_ < 0) d_ = -d_; \
    if (d_ > (eps)) { \
        tests_failed++; \
        printf("FAIL %s:%d: %s == %f, expected %f\n", __FILE__, __LINE__, #actual, a_, e_); \
    } \
} while (0)

#define TEST_REPORT() ( \
    printf("%s: %d checks, %d failed\n", __FILE__, tests_run, tests_failed), \
    tests_failed == 0 ? 0 : 1)

#endif
