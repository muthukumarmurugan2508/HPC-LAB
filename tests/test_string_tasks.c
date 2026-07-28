#include "../src/string_tasks.h"
#include "test_util.h"

#include <stdlib.h>
#include <string.h>

static void test_reverse_string(void) {
    char dst[MAX_STR_LEN + 1];
    reverse_string("abcde", dst);
    CHECK_STR(dst, "edcba");
    reverse_string("ab", dst);
    CHECK_STR(dst, "ba");
    reverse_string("a", dst);
    CHECK_STR(dst, "a");
    reverse_string("", dst);
    CHECK_STR(dst, "");
}

static void test_reverse_twice_is_identity(void) {
    char once[MAX_STR_LEN + 1];
    char twice[MAX_STR_LEN + 1];
    reverse_string("hpclab", once);
    reverse_string(once, twice);
    CHECK_STR(twice, "hpclab");
}

static void test_is_palindrome(void) {
    CHECK_INT(is_palindrome("aba"), 1);
    CHECK_INT(is_palindrome("abba"), 1);
    CHECK_INT(is_palindrome("a"), 1);
    CHECK_INT(is_palindrome(""), 1);
    CHECK_INT(is_palindrome("abc"), 0);
    CHECK_INT(is_palindrome("abca"), 0);
    CHECK_INT(is_palindrome("Aba"), 0);
}

static void test_count_char(void) {
    CHECK_INT(count_char("banana", 'a'), 3);
    CHECK_INT(count_char("banana", 'n'), 2);
    CHECK_INT(count_char("banana", 'z'), 0);
    CHECK_INT(count_char("", 'a'), 0);
    CHECK_INT(count_char("aaaa", 'a'), 4);
}

static void test_generate_string_bounds(void) {
    srand(1234);
    for (int trial = 0; trial < 200; trial++) {
        char buf[MAX_STR_LEN + 1];
        memset(buf, 'X', sizeof(buf));
        generate_string(buf);
        size_t len = strlen(buf);
        CHECK(len >= 5 && len <= 9);
        for (size_t i = 0; i < len; i++) {
            CHECK(buf[i] >= 'a' && buf[i] <= 'z');
        }
    }
}

static void test_format_reverse_task(void) {
    StringTask task = {"abc", TASK_REVERSE};
    char out[200];
    format_task_result(7, &task, out, sizeof(out));
    CHECK_STR(out, "Thread 7 [REVERSE]: abc -> cba\n");
}

static void test_format_palindrome_task(void) {
    char out[200];
    StringTask yes = {"aba", TASK_PALINDROME};
    format_task_result(1, &yes, out, sizeof(out));
    CHECK_STR(out, "Thread 1 [PALINDROME]: aba -> YES\n");

    StringTask no = {"abc", TASK_PALINDROME};
    format_task_result(2, &no, out, sizeof(out));
    CHECK_STR(out, "Thread 2 [PALINDROME]: abc -> NO\n");
}

static void test_format_freq_task(void) {
    StringTask task = {"banana", TASK_FREQ};
    char out[200];
    format_task_result(3, &task, out, sizeof(out));
    CHECK_STR(out, "Thread 3 [FREQ of 'a']: banana -> 3\n");
}

/* Unknown task types fall through to the frequency branch, as in the worker. */
static void test_format_unknown_task_type(void) {
    StringTask task = {"aa", 99};
    char out[200];
    format_task_result(4, &task, out, sizeof(out));
    CHECK_STR(out, "Thread 4 [FREQ of 'a']: aa -> 2\n");
}

static void test_format_respects_buffer_size(void) {
    StringTask task = {"abcdefghijklmno", TASK_REVERSE};
    char out[16];
    memset(out, 'Z', sizeof(out));
    format_task_result(1, &task, out, sizeof(out));
    CHECK_INT(strlen(out), 15);
    CHECK_INT(out[15], '\0');
}

int main(void) {
    test_reverse_string();
    test_reverse_twice_is_identity();
    test_is_palindrome();
    test_count_char();
    test_generate_string_bounds();
    test_format_reverse_task();
    test_format_palindrome_task();
    test_format_freq_task();
    test_format_unknown_task_type();
    test_format_respects_buffer_size();
    return TEST_REPORT();
}
