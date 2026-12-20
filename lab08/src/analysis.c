#include "analysis.h"
#include <stdio.h>

static double calc_avg_latitude(const GnssModule *records, size_t count) {
    if (records == NULL || count == 0) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) sum += records[i].latitude;
    return sum / (double)count;
}

void analysis_print_all(const GnssModule *records, size_t count) {
    if (records == NULL || count == 0) {
        printf("Database is empty.\n");
        return;
    }
    gnss_print_header();
    for (size_t i = 0; i < count; ++i) gnss_print_row(&records[i]);
    printf("Average latitude: %.4f\n", calc_avg_latitude(records, count));
}

void analysis_filter_weak_signal(const GnssModule *records, size_t count) {
    if (records == NULL || count == 0) {
        printf("No records to filter.\n");
        return;
    }
    printf("Modules with satellites < %u:\n", (unsigned)MIN_SATS);
    size_t found = 0;
    for (size_t i = 0; i < count; ++i) {
        if (records[i].satellites < MIN_SATS) {
            gnss_print_row(&records[i]);
            found++;
        }
    }
    if (found == 0) printf("None.\n");
}

void analysis_stats_extra(const GnssModule *records, size_t count) {
    if (records == NULL || count == 0) {
        printf("No records for statistics.\n");
        return;
    }
    size_t best_idx = 0;
    double lon_sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
        if (records[i].satellites > records[best_idx].satellites) best_idx = i;
        lon_sum += records[i].longitude;
    }
    printf("Max satellites module: ID %u (%s), sats=%u, lat=%.4f rad\n",
           records[best_idx].receiver_id,
           records[best_idx].gnss_constellation,
           records[best_idx].satellites,
           DEG_TO_RAD(records[best_idx].latitude));
    printf("Average longitude: %.4f\n", lon_sum / (double)count);
}
