#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint32_t bv[8] = {3U, 1U, 4U, 1U, 5U, 9U, 2U, 6U};
    uint32_t bkey[4] = {0x9e3779b9U, 0x243f6a88U, 0xb7e15162U, 0xdeadbeefU};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        xxtea_encrypt_d62(bv, 8U, bkey);
        xxtea_decrypt_d62(bv, 8U, bkey);
        sink += (int64_t)bv[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("xxtea_block_d62 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
