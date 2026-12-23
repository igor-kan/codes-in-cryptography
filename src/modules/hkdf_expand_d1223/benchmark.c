#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    const uint8_t ikm[4] = {1,2,3,4}, info[4] = {'t','e','s','t'};
    kdf_prk_t prk = kdf_extract_d1223(99ULL, ikm, 4);
    uint8_t okm[24];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        kdf_expand_d1223(prk, info, 4, okm, 24);
    sink = sink + (int64_t)okm[iter & 15];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("hkdf_expand_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
