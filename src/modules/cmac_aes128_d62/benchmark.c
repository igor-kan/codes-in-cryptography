#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    const uint8_t bkey[16] = {0x2bU, 0x7eU, 0x15U, 0x16U, 0x28U, 0xaeU, 0xd2U, 0xa6U,
                              0xabU, 0xf7U, 0x15U, 0x88U, 0x09U, 0xcfU, 0x4fU, 0x3cU};
    uint8_t bmsg[64];
    for (size_t i = 0U; i < sizeof bmsg; ++i) bmsg[i] = (uint8_t)(i * 13U + 5U);
    cmac_aes128_ctx_d62_t bctx;
    (void)cmac_aes128_init_d62(&bctx, bkey);
    uint8_t btag[16];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        cmac_aes128_d62(&bctx, bmsg, sizeof bmsg, btag);
        sink += (int64_t)btag[iter & 15];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("cmac_aes128_d62 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
