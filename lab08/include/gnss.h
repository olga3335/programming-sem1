#ifndef LAB08_GNSS_H
#define LAB08_GNSS_H

#include <stddef.h>
#include <stdint.h>
#include "config.h"

#define GNSS_PI 3.14159265358979323846
#define DEG_TO_RAD(d) (((d) * GNSS_PI) / 180.0)

typedef struct {
    double latitude;
    double longitude;
    uint32_t receiver_id;
    char gnss_constellation[GNSS_NAME_LEN];
    uint8_t satellites;
} GnssModule;

static inline double deg_to_rad_inline(double deg) {
    return (deg * GNSS_PI) / 180.0;
}

int gnss_input_record(GnssModule *out_record);
void gnss_print_header(void);
void gnss_print_row(const GnssModule *record);

#endif
