#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    const uint32_t k[4] = {3,1,4,1}; uint32_t v[2] = {5,9};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        tea_enc_d1224(v, k);
    sink = sink + (int64_t)(v[0] ^ v[1]);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("tea_classic_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
