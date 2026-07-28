#include "str_utils.h"

#include <stdlib.h>
#include <string.h>

void hpc_random_string(char *dst, int min_len, int max_len) {
    int span = max_len - min_len + 1;
    int len = min_len + (rand() % span);
    for (int i = 0; i < len; i++) {
        dst[i] = 'a' + (rand() % 26);
    }
    dst[len] = '\0';
}

void hpc_reverse_string(const char *src, char *dst) {
    size_t len = strlen(src);
    for (size_t i = 0; i < len; i++) {
        dst[i] = src[len - 1 - i];
    }
    dst[len] = '\0';
}

int hpc_is_palindrome(const char *src) {
    size_t len = strlen(src);
    for (size_t i = 0; i < len / 2; i++) {
        if (src[i] != src[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

int hpc_count_char(const char *src, char c) {
    int count = 0;
    for (size_t i = 0; src[i] != '\0'; i++) {
        if (src[i] == c) {
            count++;
        }
    }
    return count;
}
