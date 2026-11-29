#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t bmsg[256];
    for (size_t i = 0U; i < sizeof bmsg; ++i) bmsg[i] = (uint8_t)(i * 17U + 1U);
    uint8_t bdig[16];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        md4_digest_d62(bmsg, sizeof bmsg, bdig);
        sink += (int64_t)bdig[iter & 15];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("md4_digest_d62 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
