#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    fibonacci_lfsr_d69_t ctx;
    fibonacci_lfsr_d69_init(&ctx, 0xACE1U, 0xB400U);
    uint8_t bsrc[64];
    uint8_t bout[64];
    for (size_t i = 0U; i < 64U; ++i) bsrc[i] = (uint8_t)(i * 73U + 11U);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        fibonacci_lfsr_d69_crypt(&ctx, bsrc, 64U, bout);
        sink += (int64_t)bout[iter & 63];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("fibonacci_lfsr_d69 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
