#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint32_t k[4] = {11,22,33,44}, v[2] = {1,2};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        xtea_enc_d1223(v, k);
    sink = sink + (int64_t)(v[0] ^ v[1]);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("xtea_feistel_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
