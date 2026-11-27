#include <stdio.h>
// Прототип функції згідно з методичкою
int sum_of_digits(int number);

int main() {
    int num;
    
    printf("--- Laboratorna robota #4, Zavdannya 1 (Variant 6) ---\n");

    while (1) {
        printf("Vvedit tilye chislo (0 dlya vihodu): ");
        if (scanf("%d", &num) != 1) {
            printf("Pomylka vvodu!\n");
            break;
        }

        // Якщо введено 0, виводимо загальну кількість оброблених цифр (статичний стан)
        if (num == 0) {
            printf("Zagalna kilkist obroblenih cyfr za vsi vyklyky: %d\n", sum_of_digits(0));
            break;
        }

        int result = sum_of_digits(num);
        printf("Suma cyfr chisla %d dorivnyue: %d\n", num, result);
    }

    return 0;
}

// Підпрограма обчислення суми цифр з використанням static-змінної
int sum_of_digits(int number) {
    static int total_digits_count = 0; // Накопичує стан між викликами

    if (number == 0) {
        return total_digits_count;
    }

    int sum = 0;
    int temp = number < 0 ? -number : number;

    while (temp > 0) {
        sum += temp % 10;
        temp /= 10;
        total_digits_count++; // Накопичуємо загальну кількість цифр
    }

    return sum;
}