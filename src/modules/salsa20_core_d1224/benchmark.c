#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint32_t in[16], out[16]; for (int i=0;i<16;++i) in[i]=(uint32_t)i;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        in[6] = (uint32_t)iter;
    salsa20_core_d1224(in, out);
    sink = sink + (int64_t)(out[0] ^ out[15]);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("salsa20_core_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
