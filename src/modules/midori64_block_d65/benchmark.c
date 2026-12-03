#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    midori64_key_d65_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 37U + 3U);
    midori64_set_key_d65(&key, mk);
    uint8_t bpt[8] = {9U,7U,5U,3U,1U,2U,4U,6U};
    uint8_t bout[8];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        midori64_encrypt_block_d65(&key, bpt, bout);
        sink += (int64_t)bout[iter & 7];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("midori64_block_d65 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
