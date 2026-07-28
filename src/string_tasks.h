#ifndef STRING_TASKS_H
#define STRING_TASKS_H

#include <stddef.h>

#define MAX_STR_LEN 15

#define TASK_REVERSE 0
#define TASK_PALINDROME 1
#define TASK_FREQ 2

typedef struct {
    char data[MAX_STR_LEN + 1];
    int task_type;
} StringTask;

/* Writes a random lowercase string of length 5..9 (NUL terminated) into str. */
void generate_string(char *str);

/* Writes the reverse of src into dst (dst must hold strlen(src) + 1 bytes). */
void reverse_string(const char *src, char *dst);

/* Returns 1 when str reads the same forwards and backwards, 0 otherwise. */
int is_palindrome(const char *str);

/* Returns how many times c occurs in str. */
int count_char(const char *str, char c);

/* Formats the result line for a task, as produced by a worker thread. */
void format_task_result(int thread_id, const StringTask *task, char *out, size_t out_size);

#endif
