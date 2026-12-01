#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t bpw[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    uint8_t bsalt[8] = {9U,10U,11U,12U,13U,14U,15U,16U};
    uint8_t bkey[32];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        balloon_kdf_d64(bpw, 8U, bsalt, 8U, bkey);
        sink += (int64_t)bkey[iter & 31];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("balloon_kdf_d64 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
