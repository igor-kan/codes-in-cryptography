#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    sm4_key_d65_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 29U + 1U);
    sm4_set_key_d65(&key, mk);
    uint8_t bpt[16] = {1U,2U,3U,4U,5U,6U,7U,8U,9U,10U,11U,12U,13U,14U,15U,16U};
    uint8_t bout[16];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sm4_encrypt_block_d65(&key, bpt, bout);
        sink += (int64_t)bout[iter & 15];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("sm4_block_d65 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
