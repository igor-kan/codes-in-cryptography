#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    lwe_regev_d67_key_t key;
    lwe_regev_d67_init(&key, 4093U, 2024ULL);
    uint32_t bct[LWE_REGEV_D67_N + 1U];
    uint8_t bbit = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        lwe_regev_d67_encrypt(&key, (uint8_t)(iter & 1), (uint64_t)(iter + 1), bct);
        lwe_regev_d67_decrypt(&key, bct, &bbit);
        sink += (int64_t)bbit + (int64_t)bct[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("lwe_regev_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
