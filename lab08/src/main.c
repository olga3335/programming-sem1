#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "gnss.h"
#include "storage.h"
#include "analysis.h"

static void seed_default_db(void) {
    GnssModule sample[] = {
        {50.2547, 28.6587, 1001u, "GPS",     9u},
        {48.4647, 35.0462, 1002u, "Galileo", 3u},
        {50.4501, 30.5234, 1003u, "GLONASS", 6u},
        {49.8397, 24.0297, 1004u, "BeiDou",  2u},
        {46.4825, 30.7233, 1005u, "GPS",     11u},
        {47.8388, 35.1396, 1006u, "Galileo", 3u}
    };
    size_t count = sizeof(sample) / sizeof(sample[0]);
    if (storage_save_all(DB_FILENAME, sample, count)) {
        printf("Created %s with %zu records.\n", DB_FILENAME, count);
    }
}

int main(void) {
    int choice = -1;
    while (choice != 0) {
        printf("\n=== GNSS DB Menu (MIN_SATS=%u) ===\n", (unsigned)MIN_SATS);
        printf("1. Create sample DB\n2. Show all\n3. Weak signal\n4. Extra stats\n5. Update record\n0. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }
        switch (choice) {
            case 1: seed_default_db(); break;
            case 2: {
                size_t n = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &n);
                analysis_print_all(arr, n);
                free(arr);
                break;
            }
            case 3: {
                size_t n = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &n);
                analysis_filter_weak_signal(arr, n);
                free(arr);
                break;
            }
            case 4: {
                size_t n = 0;
                GnssModule *arr = storage_load(DB_FILENAME, &n);
                analysis_stats_extra(arr, n);
                free(arr);
                break;
            }
            case 5: {
                size_t idx = 0;
                GnssModule upd;
                printf("Index: ");
                if (scanf("%zu", &idx) != 1) break;
                if (!gnss_input_record(&upd)) { printf("Invalid input.\n"); break; }
                if (storage_update_record(DB_FILENAME, idx, &upd)) printf("Updated #%zu.\n", idx);
                else printf("Failed.\n");
                break;
            }
            case 0: break;
            default: printf("Unknown option.\n"); break;
        }
    }
    printf("Total I/O operations: %u\n", g_io_ops);
    return 0;
}
