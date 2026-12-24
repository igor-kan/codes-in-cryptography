#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint64_t st[8] = {1,2,3,4,5,6,7,8};
    uint8_t blk[128]; for (int i=0;i<128;++i) blk[i]=(uint8_t)i;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        blk[0] = (uint8_t)iter;
    sha512_compress_d1224(st, blk);
    sink = sink + (int64_t)st[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("sha512_sched_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
