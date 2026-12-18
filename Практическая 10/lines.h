#ifndef LINES_H
#define LINES_H
#include <stddef.h>

typedef struct {
    char **items;
    size_t count;
} Lines;

int read_lines(const char *path, Lines *lines);
void free_lines(Lines *lines);
#endif
