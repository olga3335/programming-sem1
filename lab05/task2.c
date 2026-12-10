#include <stdio.h>
#include <stdint.h>

static void print_bin32(uint32_t value) {
    for (int bit = 31; bit >= 0; bit--) {
        putchar((value & (1u << bit)) ? '1' : '0');
        if (bit % 4 == 0 && bit != 0) {
            putchar(' ');
        }
    }
    putchar('\n');
}

int main(void) {
    uint32_t reg = 0x00000000u;

    /* 1. Встановити біт 10 (1u << 10) */
    reg |= (1u << 10);

    /* 2. Встановити біт 6 (1u << 6) */
    reg |= (1u << 6);

    /* 3. Перемкнути біт 22 (1u << 22) */
    reg ^= (1u << 22);

    /* 4. Скинути біт 3 (~(1u << 3)) */
    reg &= ~(1u << 3);

    /* 5. Перевірити стан біта 10 */
    int bit10_is_set = (reg & (1u << 10)) != 0;

    printf("Регістр (hex): 0x%08X\n", reg);
    printf("Регістр (bin): ");
    print_bin32(reg);
    printf("Біт 10 встановлено: %s\n", bit10_is_set ? "ТАК" : "НІ");

    return 0;
}