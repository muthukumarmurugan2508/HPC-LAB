#include "../src/text_filter.h"
#include "test_util.h"

#include <string.h>

static void test_push_pop_is_lifo(void) {
    LineBuffer buf;
    char out[MAXLINE];
    line_buffer_init(&buf);
    CHECK_INT(line_buffer_push(&buf, "first"), 1);
    CHECK_INT(line_buffer_push(&buf, "second"), 1);
    CHECK_INT(buf.count, 2);
    CHECK_INT(line_buffer_pop(&buf, out), 1);
    CHECK_STR(out, "second");
    CHECK_INT(line_buffer_pop(&buf, out), 1);
    CHECK_STR(out, "first");
    CHECK_INT(buf.count, 0);
}

static void test_pop_empty(void) {
    LineBuffer buf;
    char out[MAXLINE] = "untouched";
    line_buffer_init(&buf);
    CHECK_INT(line_buffer_pop(&buf, out), 0);
    CHECK_STR(out, "untouched");
}

static void test_push_until_full(void) {
    LineBuffer buf;
    line_buffer_init(&buf);
    for (int i = 0; i < SIZE; i++) {
        CHECK_INT(line_buffer_push(&buf, "line"), 1);
    }
    CHECK_INT(line_buffer_push(&buf, "overflow"), 0);
    CHECK_INT(buf.count, SIZE);
}

static void test_push_after_full_then_pop(void) {
    LineBuffer buf;
    char out[MAXLINE];
    line_buffer_init(&buf);
    for (int i = 0; i < SIZE; i++) {
        line_buffer_push(&buf, "line");
    }
    CHECK_INT(line_buffer_push(&buf, "overflow"), 0);
    CHECK_INT(line_buffer_pop(&buf, out), 1);
    CHECK_INT(line_buffer_push(&buf, "overflow"), 1);
    CHECK_INT(line_buffer_pop(&buf, out), 1);
    CHECK_STR(out, "overflow");
}

static void test_push_truncates_long_line(void) {
    LineBuffer buf;
    char long_line[MAXLINE * 2];
    char out[MAXLINE];
    memset(long_line, 'x', sizeof(long_line) - 1);
    long_line[sizeof(long_line) - 1] = '\0';

    line_buffer_init(&buf);
    CHECK_INT(line_buffer_push(&buf, long_line), 1);
    CHECK_INT(line_buffer_pop(&buf, out), 1);
    CHECK_INT(strlen(out), MAXLINE - 1);
}

static void test_line_matches(void) {
    CHECK_INT(line_matches("this is important stuff\n", "important"), 1);
    CHECK_INT(line_matches("important\n", "important"), 1);
    CHECK_INT(line_matches("nothing here\n", "important"), 0);
    CHECK_INT(line_matches("", "important"), 0);
    CHECK_INT(line_matches("anything", ""), 1);
    CHECK_INT(line_matches("Important", "important"), 0);
}

int main(void) {
    test_push_pop_is_lifo();
    test_pop_empty();
    test_push_until_full();
    test_push_after_full_then_pop();
    test_push_truncates_long_line();
    test_line_matches();
    return TEST_REPORT();
}
