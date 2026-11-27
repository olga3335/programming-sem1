#include <stdio.h>
#include <stdint.h>

// Прототипи функцій пакування та розпакування
uint16_t pack_telemetry(uint8_t day, uint8_t month, uint8_t year, uint8_t is_valid);
void unpack_telemetry(uint16_t packed_data, uint8_t *day, uint8_t *month, uint8_t *year, uint8_t *is_valid);

int main() {
    printf("--- Laboratorna robota #4, Zavdannya 3 (Variant 6) ---\n");

    // Вихідні параметри для тестування (наприклад, дата: 13.11.26, валідна)
    uint8_t original_day = 13;
    uint8_t original_month = 11;
    uint8_t original_year = 26;     // 26 означає 2026 рік
    uint8_t original_valid = 1;

    printf("Pochatkovi parametry:\n");
    printf("  Den: %u\n", original_day);
    printf("  Misyats: %u\n", original_month);
    printf("  Rik (vid 2000): %u\n", original_year);
    printf("  Validnist: %u\n", original_valid);

    // Пакування в єдине 16-бітне слово
    uint16_t packed_word = pack_telemetry(original_day, original_month, original_year, original_valid);
    
    printf("\nPakuvannya:\n");
    printf("  Sformovane slovo (HEX): 0x%04X\n", packed_word);

    // Змінні для відновлених даних
    uint8_t restored_day = 0;
    uint8_t restored_month = 0;
    uint8_t restored_year = 0;
    uint8_t restored_valid = 0;

    // Розпакування назад
    unpack_telemetry(packed_word, &restored_day, &restored_month, &restored_year, &restored_valid);

    printf("\nRozpakuvannya:\n");
    printf("  Vidnovlenyy den: %u\n", restored_day);
    printf("  Vidnovlenyy misyats: %u\n", restored_month);
    printf("  Vidnovlenyy rik: %u\n", restored_year);
    printf("  Vidnovlena validnist: %u\n", restored_valid);

    // Перевірка ідентичності
    if (original_day == restored_day && 
        original_month == restored_month && 
        original_year == restored_year && 
        original_valid == restored_valid) {
        printf("\nUSPIH: Vsi parametry povnistiu identychni!\n");
    } else {
        printf("\nPOMYLKA: Dani ne zbigayutsya!\n");
    }

    return 0;
}

// Функція пакування параметрів у 16-бітне слово за допомогою зсувів (<<) та побітового АБО (|)
uint16_t pack_telemetry(uint8_t day, uint8_t month, uint8_t year, uint8_t is_valid) {
    uint16_t word = 0;
    
    word |= (day & 0x1F);               // Біти 0..4 (маска 0x1F = 31 у двійковій)
    word |= ((month & 0x0F) << 5);      // Біти 5..8 (маска 0x0F = 15)
    word |= ((year & 0x3F) << 9);       // Біти 9..14 (маска 0x3F = 63)
    word |= ((is_valid & 0x01) << 15);  // Біт 15 (прапорець)

    return word;
}

// Функція розпакування за допомогою масок та зсувів праворуч (>>)
void unpack_telemetry(uint16_t packed_data, uint8_t *day, uint8_t *month, uint8_t *year, uint8_t *is_valid) {
    *day = packed_data & 0x1F;
    *month = (packed_data >> 5) & 0x0F;
    *year = (packed_data >> 9) & 0x3F;
    *is_valid = (packed_data >> 15) & 0x01;
}