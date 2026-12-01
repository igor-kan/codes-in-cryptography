#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t bmsg[32];
    for (size_t i = 0U; i < 32U; ++i) bmsg[i] = (uint8_t)(i * 3U + 1U);
    uint8_t bdig[32];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        groestl256_hash_d64(bmsg, 32U, bdig);
        sink += (int64_t)bdig[iter & 31];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("groestl256_hash_d64 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
