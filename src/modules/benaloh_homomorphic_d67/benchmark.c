#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    benaloh_homomorphic_d67_key_t key;
    benaloh_homomorphic_d67_init(&key, 113ULL, 131ULL, 7U);
    uint64_t bct = 0U;
    uint32_t bm = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        benaloh_homomorphic_d67_encrypt(&key, (uint32_t)(iter % 7), (uint64_t)(iter + 2), &bct);
        benaloh_homomorphic_d67_decrypt(&key, bct, &bm);
        sink += (int64_t)bm;
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("benaloh_homomorphic_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
