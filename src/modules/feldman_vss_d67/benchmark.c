#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    feldman_vss_d67_params_t params;
    feldman_vss_d67_init(&params, 607ULL, 101ULL, 2ULL, 3U, 5U);
    feldman_vss_d67_shares_t bshares;
    feldman_vss_d67_comms_t bcomms;
    uint32_t bidx[3] = {1U, 2U, 3U};
    uint32_t bval[3];
    uint32_t bsec = 0U;
    bool bok = false;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        feldman_vss_d67_split(&params, (uint32_t)(iter % 101), (uint64_t)(iter + 1), &bshares, &bcomms);
        bval[0] = bshares.share[0];
        bval[1] = bshares.share[1];
        bval[2] = bshares.share[2];
        feldman_vss_d67_reconstruct(&params, bidx, bval, 3U, &bsec);
        feldman_vss_d67_verify_share(&params, &bcomms, 1U, bshares.share[0], &bok);
        sink += (int64_t)bsec + (int64_t)(bok ? 1 : 0);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("feldman_vss_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
