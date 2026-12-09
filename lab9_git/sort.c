#include <stdio.h>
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
int main(void)
{
    int a[] = {4, 0};
    size_t count = sizeof a / sizeof a[0];
    sort(a, count);
    for (size_t i = 0; i < count; ++i) {
        printf("%d ", a[i]);
    }
    puts("");
    return 0;
}
