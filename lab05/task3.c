#include <stdio.h>
#include <stddef.h>

int count_zero_crossings(const int *arr, size_t size, int *crossings) {
    if (arr == NULL || crossings == NULL || size < 2) {
        return 1;
    }

    int count = 0;
    const int *prev = arr;
    const int *curr = arr + 1;
    const int *end = arr + size;

    while (curr < end) {
        int prev_sign = (*prev > 0) ? 1 : ((*prev < 0) ? -1 : 0);
        int curr_sign = (*curr > 0) ? 1 : ((*curr < 0) ? -1 : 0);

        if (prev_sign != 0 && curr_sign != 0 && prev_sign != curr_sign) {
            count++;
        }

        prev = curr;
        curr++;
    }

    *crossings = count;
    return 0;
}

int main(void) {
    int signal[] = {3, 1, -2, -5, 0, 4, -1, 6};
    size_t n = sizeof(signal) / sizeof(signal[0]);

    int zero_crossings = 0;
    if (count_zero_crossings(signal, n, &zero_crossings) != 0) {
        printf("Помилка вхідних даних!\n");
        return 1;
    }

    printf("Кількість переходів через нуль: %d\n", zero_crossings);
    return 0;
}