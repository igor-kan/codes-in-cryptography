#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    simeck64_key_d64_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 17U + 5U);
    simeck64_set_key_d64(&key, mk);
    uint8_t bpt[8] = {9U, 8U, 7U, 6U, 5U, 4U, 3U, 2U};
    uint8_t bout[8];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        simeck64_encrypt_block_d64(&key, bpt, bout);
        sink += (int64_t)bout[iter & 7];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("simeck64_block_d64 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
