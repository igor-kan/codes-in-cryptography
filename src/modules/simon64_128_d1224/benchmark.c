#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint32_t k[4] = {5,6,7,8}, rk[44], blk[2] = {1, 2};
    simon64_expand_d1224(k, rk);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        simon64_enc_d1224(blk, rk);
    sink = sink + (int64_t)blk[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("simon64_128_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
