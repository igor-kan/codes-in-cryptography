#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    miller_rabin_d68_ctx_t ctx;
    miller_rabin_d68_init(&ctx, 8U);
    bool bpr = false;
    uint64_t bnp = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        uint64_t bn = (uint64_t)(1000 + iter * 2);
        miller_rabin_d68_test(&ctx, bn, &bpr);
        miller_rabin_d68_next_prime(&ctx, bn, &bnp);
        sink += (int64_t)(bpr ? 1 : 0) + (int64_t)(bnp & 0xffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("miller_rabin_d68 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
