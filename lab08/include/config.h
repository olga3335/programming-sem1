#ifndef LAB08_CONFIG_H
#define LAB08_CONFIG_H

#define DB_FILENAME "database.bin"
#define MAX_RECORDS 1024
#define GNSS_NAME_LEN 16

#ifndef MIN_SATS
#define MIN_SATS 4u
#endif

#ifdef DEBUG
#include <stdio.h>
#define LOG_DEBUG(...)                                                     \
    do {                                                                   \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__);            \
        fprintf(stderr, __VA_ARGS__);                                      \
        fputc('\n', stderr);                                               \
    } while (0)
#else
#define LOG_DEBUG(...) ((void)0)
#endif

#endif
