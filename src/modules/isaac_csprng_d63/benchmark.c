#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    isaac_state_d63_t bst;
    isaac_seed_d63(&bst, 0x1234abcd5678ef90ULL);
    uint8_t bout[64];
    (void)isaac_bytes_d63(&bst, bout, sizeof bout);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink += (int64_t)isaac_next_u32_d63(&bst);
        sink += (int64_t)bout[iter & 63];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("isaac_csprng_d63 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
