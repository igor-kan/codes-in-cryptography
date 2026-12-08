#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    asmuth_bloom_d66_params_t params;
    asmuth_bloom_d66_init(&params);
    asmuth_bloom_d66_shares_t shares;
    uint32_t idx[3] = {0U,1U,2U};
    uint32_t val[3];
    uint32_t sec = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        asmuth_bloom_d66_split(&params, (uint32_t)(iter & 255), (uint64_t)(iter + 1), &shares);
        val[0] = shares.share[0];
        val[1] = shares.share[1];
        val[2] = shares.share[2];
        asmuth_bloom_d66_reconstruct(&params, idx, val, 3U, &sec);
        sink += (int64_t)sec;
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("asmuth_bloom_d66 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
