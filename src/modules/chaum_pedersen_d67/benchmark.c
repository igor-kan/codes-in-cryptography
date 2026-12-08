#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    chaum_pedersen_d67_key_t key;
    chaum_pedersen_d67_init(&key, 1000003ULL, 2ULL, 123ULL, 456ULL);
    uint64_t ba = 0U;
    uint64_t bb = 0U;
    uint64_t bs = 0U;
    bool bok = false;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        chaum_pedersen_d67_prove(&key, (uint64_t)(iter + 1), (uint64_t)(iter + 3), &ba, &bb, &bs);
        chaum_pedersen_d67_verify(&key, ba, bb, (uint64_t)(iter + 3), bs, &bok);
        sink += (int64_t)(bok ? 1 : 0) + (int64_t)(bs & 0xffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("chaum_pedersen_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
