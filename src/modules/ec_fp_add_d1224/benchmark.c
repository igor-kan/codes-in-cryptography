#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    ec_pt_t g = {5ULL, 1ULL, false};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        ec_pt_t r = ec_mul_d1224(g, (uint64_t)(iter % 18) + 1ULL, 2ULL, 17ULL);
    sink = sink + (int64_t)(r.x + r.y);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("ec_fp_add_d1224 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
