#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint64_t x = 314159ULL, y = zkp_pow_d1223(ZKP_G, x);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        schnorr_pf_t pf = zkp_prove_d1223(x, 271828ULL + (uint64_t)iter, y, (uint64_t)iter);
    sink = sink + (int64_t)zkp_verify_d1223(y, (uint64_t)iter, pf);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("schnorr_zkp_id_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
