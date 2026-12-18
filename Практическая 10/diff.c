#include "diff.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_line(FILE *report, char sign, size_t number, const char *line)
{
    printf("%c%4zu  %s\n", sign, number, line);
    fprintf(report, "%c%4zu  %s\n", sign, number, line);
}

int write_diff(const Lines *a, const Lines *b, const char *path)
{
    size_t rows = a->count + 1, cols = b->count + 1;
    if (rows > SIZE_MAX / sizeof(size_t) / cols || rows * cols > 16000000) {
        fputs("Файлы слишком велики для таблицы LCS.\n", stderr);
        return 0;
    }
    size_t *table = calloc(rows * cols, sizeof *table);
    if (!table) {
        fputs("Недостаточно памяти.\n", stderr);
        return 0;
    }

    for (size_t i = a->count; i-- > 0;) {
        for (size_t j = b->count; j-- > 0;) {
            size_t down = table[(i + 1) * cols + j];
            size_t right = table[i * cols + j + 1];
            if (strcmp(a->items[i], b->items[j]) == 0) {
                table[i * cols + j] = 1 + table[(i + 1) * cols + j + 1];
            } else {
                table[i * cols + j] = down > right ? down : right;
            }
        }
    }

    FILE *report = fopen(path, "w");
    if (!report) {
        perror(path);
        free(table);
        return 0;
    }
    size_t i = 0, j = 0, same = 0, removed = 0, added = 0;
    while (i < a->count || j < b->count) {
        if (i < a->count && j < b->count && strcmp(a->items[i], b->items[j]) == 0) {
            print_line(report, ' ', i + 1, a->items[i]);
            ++i;
            ++j;
            ++same;
        } else if (i < a->count && (j == b->count ||
                   table[(i + 1) * cols + j] >= table[i * cols + j + 1])) {
            print_line(report, '-', i + 1, a->items[i]);
            ++i;
            ++removed;
        } else {
            print_line(report, '+', j + 1, b->items[j]);
            ++j;
            ++added;
        }
    }
    const char *summary = "Итого: %zu общих, %zu удалено, %zu добавлено.\n";
    printf(summary, same, removed, added);
    fprintf(report, summary, same, removed, added);
    int failed = ferror(report);
    if (fclose(report) != 0) {
        failed = 1;
    }
    if (failed) {
        fprintf(stderr, "Ошибка записи: %s\n", path);
    }
    free(table);
    return !failed;
}
