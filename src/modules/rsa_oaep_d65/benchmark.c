#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    rsa_oaep_d65_t key;
    rsa_oaep_d65_init(&key, 2147483647ULL, 2147483629ULL, 65537ULL);
    uint8_t bmsg[2] = {0x10U,0x20U};
    uint8_t bseed[2] = {0x33U,0x44U};
    uint8_t bct[8];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        rsa_oaep_d65_encrypt(&key, bmsg, 2U, bseed, bct, sizeof(bct));
        sink += (int64_t)bct[iter & 7];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("rsa_oaep_d65 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
