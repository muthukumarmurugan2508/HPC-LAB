#ifndef TEXT_FILTER_H
#define TEXT_FILTER_H

#define SIZE 10
#define MAXLINE 100

/* LIFO buffer of text lines shared between producer and consumer threads. */
typedef struct {
    char lines[SIZE][MAXLINE];
    int count;
} LineBuffer;

void line_buffer_init(LineBuffer *buf);

/* Pushes line onto the buffer. Returns 1 on success, 0 when the buffer is full. */
int line_buffer_push(LineBuffer *buf, const char *line);

/* Pops the most recently pushed line into out. Returns 1 on success, 0 when empty. */
int line_buffer_pop(LineBuffer *buf, char *out);

/* Returns 1 when line contains word as a substring. */
int line_matches(const char *line, const char *word);

#endif
