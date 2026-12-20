#include "gnss.h"
#include <stdio.h>
#include <string.h>

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int gnss_input_record(GnssModule *out_record) {
    if (out_record == NULL) return 0;

    printf("Receiver ID: ");
    if (scanf("%u", &out_record->receiver_id) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();

    printf("GNSS constellation: ");
    if (fgets(out_record->gnss_constellation, GNSS_NAME_LEN, stdin) == NULL) return 0;
    out_record->gnss_constellation[strcspn(out_record->gnss_constellation, "\n")] = '\0';

    printf("Latitude: ");
    if (scanf("%lf", &out_record->latitude) != 1) {
        clear_input_buffer();
        return 0;
    }

    printf("Longitude: ");
    if (scanf("%lf", &out_record->longitude) != 1) {
        clear_input_buffer();
        return 0;
    }

    unsigned int sats = 0;
    printf("Visible satellites (0..255): ");
    if (scanf("%u", &sats) != 1 || sats > 255u) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();

    out_record->satellites = (uint8_t)sats;
    return 1;
}

void gnss_print_header(void) {
    printf("%-6s %-10s %-12s %-12s %-6s\n", "ID", "GNSS", "Latitude", "Longitude", "Sats");
    printf("--------------------------------------------------\n");
}

void gnss_print_row(const GnssModule *record) {
    if (record == NULL) return;
    printf("%-6u %-10s %-12.4f %-12.4f %-6u\n",
           record->receiver_id,
           record->gnss_constellation,
           record->latitude,
           record->longitude,
           record->satellites);
}
