#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint8_t bout[256];
    a5_1_state_d62_t bst;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        a5_1_init_d62(&bst, 0x0011223344556677ULL, (uint32_t)iter);
        a5_1_keystream_d62(&bst, bout, 256U);
        sink += (int64_t)bout[iter & 255];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("a5_1_lfsr_d62 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
