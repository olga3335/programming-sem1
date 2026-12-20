#include "storage.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;
static unsigned s_error_count = 0;

static FILE *open_checked(const char *filename, const char *mode) {
    FILE *fp = fopen(filename, mode);
    if (fp == NULL) {
        s_error_count++;
        perror("fopen");
        LOG_DEBUG("open failed for %s (mode=%s, errors=%u)", filename, mode, s_error_count);
    }
    return fp;
}

int storage_save_all(const char *filename, const GnssModule *records, size_t count) {
    if (filename == NULL || records == NULL || count == 0 || count > MAX_RECORDS) return 0;
    FILE *fp = open_checked(filename, "wb");
    if (fp == NULL) return 0;

    size_t written = fwrite(records, sizeof(GnssModule), count, fp);
    g_io_ops++;
    LOG_DEBUG("wrote %zu/%zu records to %s", written, count, filename);
    return (fclose(fp) == 0 && written == count);
}

GnssModule *storage_load(const char *filename, size_t *out_count) {
    if (out_count != NULL) *out_count = 0;
    if (filename == NULL || out_count == NULL) return NULL;

    FILE *fp = open_checked(filename, "rb");
    if (fp == NULL) return NULL;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }

    long size = ftell(fp);
    if (size < 0 || (size_t)size % sizeof(GnssModule) != 0) {
        fclose(fp);
        return NULL;
    }

    size_t count = (size_t)size / sizeof(GnssModule);
    GnssModule *data = NULL;
    if (count > 0) {
        data = (GnssModule *)malloc(count * sizeof(GnssModule));
        if (data == NULL) {
            fclose(fp);
            return NULL;
        }
        rewind(fp);
        size_t read_n = fread(data, sizeof(GnssModule), count, fp);
        g_io_ops++;
        LOG_DEBUG("read %zu/%zu records from %s", read_n, count, filename);
        if (read_n != count) {
            free(data);
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    *out_count = count;
    return data;
}

int storage_update_record(const char *filename, size_t index, const GnssModule *record) {
    if (filename == NULL || record == NULL) return 0;
    FILE *fp = open_checked(filename, "rb+");
    if (fp == NULL) return 0;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }

    long size = ftell(fp);
    if (size < 0 || (size_t)size % sizeof(GnssModule) != 0) {
        fclose(fp);
        return 0;
    }

    size_t count = (size_t)size / sizeof(GnssModule);
    if (index >= count) {
        fclose(fp);
        return 0;
    }

    long offset = (long)(index * sizeof(GnssModule));
    if (fseek(fp, offset, SEEK_SET) != 0) {
        fclose(fp);
        return 0;
    }

    size_t written = fwrite(record, sizeof(GnssModule), 1, fp);
    g_io_ops++;
    LOG_DEBUG("updated record #%zu at offset %ld", index, offset);
    return (fclose(fp) == 0 && written == 1);
}
