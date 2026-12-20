#include <stdio.h>
#include <stdint.h>

typedef struct {
    double latitude;
    double longitude;
    uint32_t receiver_id;
    char gnss_constellation[16];
    uint8_t satellites;
} GnssModule;

int main(void) {
    GnssModule modules[] = {
        {50.2547, 28.6587, 1001u, "GPS",     9u},
        {48.4647, 35.0462, 1002u, "Galileo", 3u},
        {50.4501, 30.5234, 1003u, "GLONASS", 6u},
        {49.8397, 24.0297, 1004u, "BeiDou",  2u},
        {46.4825, 30.7233, 1005u, "GPS",     11u},
        {47.8388, 35.1396, 1006u, "Galileo", 3u}
    };

    const size_t count = sizeof(modules) / sizeof(modules[0]);
    printf("sizeof(GnssModule) = %zu bytes\n", sizeof(GnssModule));

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(modules, sizeof(GnssModule), count, file);
    if (written != count) {
        fprintf(stderr, "fwrite error: %zu of %zu\n", written, count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    printf("Wrote %zu records to database.bin\n", written);
    return 0;
}