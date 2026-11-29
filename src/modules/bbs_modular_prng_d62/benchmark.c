#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    bbs_state_d62_t bst;
    (void)bbs_init_d62(&bst, 1000003ULL, 999983ULL, 123456789ULL);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink += (int64_t)(bbs_next_u64_d62(&bst) >> 60);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("bbs_modular_prng_d62 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
