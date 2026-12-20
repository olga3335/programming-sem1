#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    double latitude;
    double longitude;
    uint32_t receiver_id;
    char gnss_constellation[16];
    uint8_t satellites;
} GnssModule;

static void clear_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    FILE *file = fopen("database.bin", "rb+");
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

    long struct_size = (long)sizeof(GnssModule);
    long count = file_size / struct_size;
    if (count <= 0 || file_size % struct_size != 0) {
        fprintf(stderr, "Invalid database.bin size\n");
        fclose(file);
        return 1;
    }

    long index = -1;
    printf("Enter record index to update (0..%ld): ", count - 1);
    if (scanf("%ld", &index) != 1 || index < 0 || index >= count) {
        fprintf(stderr, "Invalid index\n");
        fclose(file);
        return 1;
    }
    clear_stdin();

    long offset = index * struct_size;
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    GnssModule record;
    if (fread(&record, sizeof(GnssModule), 1, file) != 1) {
        fprintf(stderr, "Failed to read record %ld\n", index);
        fclose(file);
        return 1;
    }

    printf("Current record #%ld: ID=%u, GNSS=%s, lat=%.4f, lon=%.4f, sats=%u\n",
           index,
           record.receiver_id,
           record.gnss_constellation,
           record.latitude,
           record.longitude,
           record.satellites);

    printf("New receiver ID: ");
    if (scanf("%u", &record.receiver_id) != 1) {
        fclose(file);
        return 1;
    }
    clear_stdin();

    printf("New GNSS constellation (up to 15 chars): ");
    if (fgets(record.gnss_constellation, sizeof(record.gnss_constellation), stdin) == NULL) {
        fclose(file);
        return 1;
    }
    record.gnss_constellation[strcspn(record.gnss_constellation, "\n")] = '\0';

    printf("New latitude: ");
    if (scanf("%lf", &record.latitude) != 1) {
        fclose(file);
        return 1;
    }

    printf("New longitude: ");
    if (scanf("%lf", &record.longitude) != 1) {
        fclose(file);
        return 1;
    }

    unsigned int sats_input = 0;
    printf("New satellites count (0..255): ");
    if (scanf("%u", &sats_input) != 1 || sats_input > 255u) {
        fprintf(stderr, "Invalid satellites count\n");
        fclose(file);
        return 1;
    }
    record.satellites = (uint8_t)sats_input;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&record, sizeof(GnssModule), 1, file) != 1) {
        fprintf(stderr, "Failed to write updated record %ld\n", index);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    printf("Record #%ld updated successfully.\n", index);
    return 0;
}