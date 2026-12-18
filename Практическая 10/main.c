#include "diff.h"
#include "lines.h"
#include <stdio.h>
#include <string.h>

static int compare(const char *first, const char *second)
{
    Lines a = {0}, b = {0};
    int status = 1;
    if (read_lines(first, &a) && read_lines(second, &b)) {
        if (a.count == 0 || b.count == 0) {
            puts("Один или оба файла пусты.");
        }
        printf("Сравниваем %s и %s\n", first, second);
        status = write_diff(&a, &b, "diff.txt") ? 0 : 1;
    }
    free_lines(&a);
    free_lines(&b);
    return status;
}

static int read_path(const char *prompt, char *path, size_t capacity)
{
    printf("%s", prompt);
    if (!fgets(path, (int)capacity, stdin)) {
        return 0;
    }
    size_t end = strcspn(path, "\r\n");
    if (path[end] == '\0' && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }
    path[end] = '\0';
    return end != 0;
}

int main(int argc, char **argv)
{
    if (argc == 3) {
        return compare(argv[1], argv[2]);
    }
    if (argc != 1) {
        fputs("Использование: filediff [a.txt b.txt]\n", stderr);
        return 1;
    }
    char mode[32], first[1024], second[1024];
    for (;;) {
        puts("\n=== Сравнение файлов ===");
        puts("1. Сравнить примеры a.txt и b.txt");
        puts("2. Указать имена файлов");
        puts("0. Выход");
        if (!fgets(mode, sizeof mode, stdin) || mode[0] == '0') {
            break;
        }
        if (mode[0] == '1') {
            compare("a.txt", "b.txt");
        } else if (mode[0] == '2') {
            if (read_path("Первый файл: ", first, sizeof first) &&
                read_path("Второй файл: ", second, sizeof second)) {
                compare(first, second);
            } else {
                puts("Введите корректные пути.");
            }
        } else {
            puts("Неизвестный пункт.");
        }
    }
    return 0;
}
