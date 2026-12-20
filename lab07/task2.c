#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    double latitude;
    double longitude;
    uint32_t receiver_id;
    char gnss_constellation[16];
    uint8_t satellites;
} GnssModule;

int main(void) {
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    long file_size = ftell(file);
    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return 1;
    }

    size_t struct_size = sizeof(GnssModule);
    if ((size_t)file_size % struct_size != 0) {
        fprintf(stderr, "Invalid file size (%ld bytes) for GnssModule\n", file_size);
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / struct_size;
    if (count == 0) {
        printf("Database is empty.\n");
        fclose(file);
        return 0;
    }

    GnssModule *modules = (GnssModule *)malloc(count * struct_size);
    if (modules == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read_count = fread(modules, struct_size, count, file);
    if (read_count != count) {
        fprintf(stderr, "Read error: %zu of %zu records\n", read_count, count);
        free(modules);
        modules = NULL;
        fclose(file);
        return 1;
    }

    printf("Total records: %zu (file size: %ld bytes)\n\n", count, file_size);
    printf("%-6s %-10s %-12s %-12s %-4s\n", "ID", "GNSS", "Latitude", "Longitude", "Sats");
    printf("------------------------------------------------\n");

    double lat_sum = 0.0;
    size_t weak_count = 0;

    for (size_t i = 0; i < count; ++i) {
        printf("%-6u %-10s %-12.4f %-12.4f %-4u\n",
               modules[i].receiver_id,
               modules[i].gnss_constellation,
               modules[i].latitude,
               modules[i].longitude,
               modules[i].satellites);
        lat_sum += modules[i].latitude;
    }

    printf("\nUnreliable signal (satellites < 4):\n");
    for (size_t i = 0; i < count; ++i) {
        if (modules[i].satellites < 4u) {
            printf("  ID %u (%s): %u satellites, lat %.4f\n",
                   modules[i].receiver_id,
                   modules[i].gnss_constellation,
                   modules[i].satellites,
                   modules[i].latitude);
            weak_count++;
        }
    }

    if (weak_count == 0) {
        printf("  None\n");
    }

    printf("\nAverage latitude: %.4f\n", lat_sum / (double)count);

    free(modules);
    modules = NULL;

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    return 0;
}