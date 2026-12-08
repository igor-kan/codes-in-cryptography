#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    goldwasser_micali_d66_key_t key;
    goldwasser_micali_d66_init(&key, 10007ULL, 10039ULL);
    uint8_t bits[16];
    for (size_t i = 0U; i < 16U; ++i) bits[i] = (uint8_t)(i & 1U);
    uint8_t bct[64];
    size_t bctlen = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        goldwasser_micali_d66_encrypt(&key, bits, 16U, (uint64_t)(iter + 1), bct, sizeof(bct), &bctlen);
        sink += (int64_t)(bct[iter & 63] ^ (uint8_t)bctlen);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("goldwasser_micali_d66 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
