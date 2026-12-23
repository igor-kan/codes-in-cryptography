#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t msg[32], dig[32];
    for (int i = 0; i < 32; ++i) msg[i] = (uint8_t)i;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        msg[0] = (uint8_t)iter;
    sha256_digest_d1223(msg, 32, dig);
    sink = sink + (int64_t)dig[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("sha256_compress_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
