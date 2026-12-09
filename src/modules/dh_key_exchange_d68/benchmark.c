#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    dh_key_exchange_d68_params_t params;
    dh_key_exchange_d68_init(&params, 1000003ULL, 2ULL);
    uint64_t bpub = 0U;
    uint64_t bsec = 0U;
    dh_key_exchange_d68_public(&params, 54321ULL, &bpub);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        dh_key_exchange_d68_shared(&params, (uint64_t)(iter + 1), bpub, &bsec);
        sink += (int64_t)(bsec & 0xffffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("dh_key_exchange_d68 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
