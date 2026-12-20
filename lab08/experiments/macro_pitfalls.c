#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

#define GNSS_PI 3.14159265358979323846
#define DEG_TO_RAD(d) (((d) * GNSS_PI) / 180.0)

static inline int square_i(int x) {
    return x * x;
}

static inline double deg_to_rad_inline(double deg) {
    return (deg * GNSS_PI) / 180.0;
}

static int next_value(void) {
    static int counter = 0;
    return ++counter;
}

int main(void) {
    printf("SQUARE_BAD(2 + 3) = %d (expected 25)\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));

    int r_macro = SQUARE(next_value());
    printf("SQUARE(next_value()) = %d (counter after macro)\n", r_macro);

    int r_inline = square_i(next_value());
    printf("square_i(next_value()) = %d (counter after inline)\n", r_inline);

    printf("DEG_TO_RAD(90.0)       = %.6f\n", DEG_TO_RAD(90.0));
    printf("deg_to_rad_inline(90.0)= %.6f\n", deg_to_rad_inline(90.0));
    return 0;
}
