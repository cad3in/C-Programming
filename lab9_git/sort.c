#include <stddef.h>

void sort(int a[], size_t count)
{
    for (size_t i = 1; i < count; ++i) {
        size_t j = i;
        while (j > 0 && a[j - 1] > a[j]) {
            int value = a[j - 1];
            a[j - 1] = a[j];
            a[j] = value;
            --j;
        }
    }
}
/* Проверяется на целых числах. */
