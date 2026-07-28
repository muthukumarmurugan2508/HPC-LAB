#include "string_tasks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_string(char *str) {
    int len = (rand() % 5) + 5;
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
}

void reverse_string(const char *src, char *dst) {
    size_t len = strlen(src);
    for (size_t i = 0; i < len; i++) {
        dst[i] = src[len - 1 - i];
    }
    dst[len] = '\0';
}

int is_palindrome(const char *str) {
    size_t len = strlen(str);
    for (size_t i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

int count_char(const char *str, char c) {
    int count = 0;
    for (size_t i = 0; str[i]; i++) {
        if (str[i] == c) count++;
    }
    return count;
}

void format_task_result(int thread_id, const StringTask *task, char *out, size_t out_size) {
    if (task->task_type == TASK_REVERSE) {
        char rev[MAX_STR_LEN + 1];
        reverse_string(task->data, rev);
        snprintf(out, out_size, "Thread %d [REVERSE]: %s -> %s\n", thread_id, task->data, rev);
    } else if (task->task_type == TASK_PALINDROME) {
        snprintf(out, out_size, "Thread %d [PALINDROME]: %s -> %s\n", thread_id, task->data,
                 is_palindrome(task->data) ? "YES" : "NO");
    } else {
        snprintf(out, out_size, "Thread %d [FREQ of 'a']: %s -> %d\n", thread_id, task->data,
                 count_char(task->data, 'a'));
    }
}
