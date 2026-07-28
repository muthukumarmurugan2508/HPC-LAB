#ifndef STR_UTILS_H
#define STR_UTILS_H

#include <stddef.h>

/* Write a NUL-terminated random lowercase string of length
   [min_len, max_len] into dst, which must hold max_len + 1 bytes. */
void hpc_random_string(char *dst, int min_len, int max_len);

/* Write the reverse of src into dst (dst must hold strlen(src) + 1 bytes). */
void hpc_reverse_string(const char *src, char *dst);

/* Return 1 if src reads the same forwards and backwards, else 0. */
int hpc_is_palindrome(const char *src);

/* Number of occurrences of c in src. */
int hpc_count_char(const char *src, char c);

#endif /* STR_UTILS_H */
