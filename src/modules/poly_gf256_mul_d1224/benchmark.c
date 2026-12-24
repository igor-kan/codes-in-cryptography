#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t acc = 0x53U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        acc = gf256_mul_d1224(acc, (uint8_t)((iter & 255) | 1));
    sink = sink + (int64_t)acc;
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("poly_gf256_mul_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
