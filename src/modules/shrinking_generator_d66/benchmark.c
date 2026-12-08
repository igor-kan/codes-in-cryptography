#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t key[8] = {9U,8U,7U,6U,5U,4U,3U,2U};
    uint8_t bsrc[64];
    uint8_t bout[64];
    for (size_t i = 0U; i < 64U; ++i) bsrc[i] = (uint8_t)(i * 3U + 1U);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        shrinking_generator_d66_crypt(key, bsrc, bout, 64U);
        sink += (int64_t)bout[iter & 63];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("shrinking_generator_d66 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
