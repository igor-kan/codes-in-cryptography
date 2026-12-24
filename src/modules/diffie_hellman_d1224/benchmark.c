#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    dh_pair_t a = dh_keygen_d1224(77777ULL);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink = sink + (int64_t)dh_shared_d1224(a.pub, (uint64_t)iter + 1ULL);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("diffie_hellman_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
