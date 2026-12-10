#include <stdio.h>
#include <stddef.h>

int count_even_odd(const int *arr, size_t size, int *even_count, int *odd_count) {
    if (arr == NULL || even_count == NULL || odd_count == NULL || size == 0) {
        return 1;
    }

    int evens = 0;
    int odds = 0;

    for (size_t i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            evens++;
        } else {
            odds++;
        }
    }

    *even_count = evens;
    *odd_count = odds;

    return 0;
}

int main(void) {
    int data[] = {12, 7, 4, 9, 0, -6, 15};
    size_t n = sizeof(data) / sizeof(data[0]);

    int even_total = 0;
    int odd_total = 0;

    if (count_even_odd(data, n, &even_total, &odd_total) != 0) {
        printf("Помилка вхідних даних!\n");
        return 1;
    }

    printf("Парних чисел: %d\n", even_total);
    printf("Непарних чисел: %d\n", odd_total);

    return 0;
}