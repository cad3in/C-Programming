#include "lines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void free_lines(Lines *lines)
{
    for (size_t i = 0; i < lines->count; ++i) {
        free(lines->items[i]);
    }
    free(lines->items);
    *lines = (Lines){0};
}

int read_lines(const char *path, Lines *lines)
{
    FILE *file = fopen(path, "rb");
    if (!file) {
        perror(path);
        return 0;
    }

    char buffer[8192];
    size_t used = 0;
    int success = 0;
    for (;;) {
        int ch = fgetc(file);
        if (ch == EOF || ch == '\n') {
            if (ferror(file)) {
                fprintf(stderr, "Ошибка чтения: %s\n", path);
                break;
            }
            if (ch == EOF && used == 0) {
                success = 1;
                break;
            }
            if (used && buffer[used - 1] == '\r') {
                --used;
            }
            char **items = realloc(lines->items, (lines->count + 1) * sizeof *items);
            if (!items) {
                fputs("Недостаточно памяти.\n", stderr);
                break;
            }
            lines->items = items;
            char *line = malloc(used + 1);
            if (!line) {
                fputs("Недостаточно памяти.\n", stderr);
                break;
            }
            memcpy(line, buffer, used);
            line[used] = '\0';
            lines->items[lines->count++] = line;
            used = 0;
        } else if (ch == '\0' || used == sizeof buffer - 1) {
            fprintf(stderr, "%s, строка %zu: нулевой байт или слишком длинная строка.\n",
                    path, lines->count + 1);
            break;
        } else {
            buffer[used++] = (char)ch;
        }
    }
    fclose(file);
    if (!success) {
        free_lines(lines);
    }
    return success;
}
