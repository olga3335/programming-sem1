#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include <stddef.h>
#include "gnss.h"

extern unsigned g_io_ops;

int storage_save_all(const char *filename, const GnssModule *records, size_t count);
GnssModule *storage_load(const char *filename, size_t *out_count);
int storage_update_record(const char *filename, size_t index, const GnssModule *record);

#endif
