#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include <stddef.h>
#include "gnss.h"

void analysis_print_all(const GnssModule *records, size_t count);
void analysis_filter_weak_signal(const GnssModule *records, size_t count);
void analysis_stats_extra(const GnssModule *records, size_t count);

#endif
