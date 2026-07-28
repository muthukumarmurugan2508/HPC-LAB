#include "text_filter.h"

#include <stdio.h>
#include <string.h>

void line_buffer_init(LineBuffer *buf) {
    buf->count = 0;
}

int line_buffer_push(LineBuffer *buf, const char *line) {
    if (buf->count >= SIZE) {
        return 0;
    }
    snprintf(buf->lines[buf->count], MAXLINE, "%s", line);
    buf->count++;
    return 1;
}

int line_buffer_pop(LineBuffer *buf, char *out) {
    if (buf->count <= 0) {
        return 0;
    }
    buf->count--;
    snprintf(out, MAXLINE, "%s", buf->lines[buf->count]);
    return 1;
}

int line_matches(const char *line, const char *word) {
    return strstr(line, word) != NULL;
}
