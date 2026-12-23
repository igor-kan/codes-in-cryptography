#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint64_t p = 1000000007ULL, q = 1000000009ULL, qinv = 500000004ULL;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink = sink + (int64_t)crt_pow_d1223(100ULL + (uint64_t)iter, 19ULL, p, q, qinv);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("rsa_crt_modexp_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
