#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    wots_key_d65_t key;
    uint8_t seed[32];
    for (size_t i = 0U; i < 32U; ++i) seed[i] = (uint8_t)(i * 9U + 3U);
    wots_keygen_d65(&key, seed);
    uint8_t bmsg[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    wots_sig_d65_t bsig;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        wots_sign_d65(&key, bmsg, 8U, bsig);
        sink += (int64_t)bsig[iter % WOTS_LEN_D65][0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("winternitz_ots_d65 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
