#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    lucas_lehmer_mersenne_d69_t ctx;
    lucas_lehmer_mersenne_d69_init(&ctx, 61U);
    bool bpr = false;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        lucas_lehmer_mersenne_d69_test(&ctx, &bpr);
        sink += (int64_t)(bpr ? 1 : 0);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("lucas_lehmer_mersenne_d69 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
