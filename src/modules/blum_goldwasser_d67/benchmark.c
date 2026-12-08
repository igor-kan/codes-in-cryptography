#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    blum_goldwasser_d67_key_t key;
    blum_goldwasser_d67_init(&key, 10007ULL, 10039ULL);
    uint8_t bsrc[32];
    uint8_t bout[32];
    uint64_t bxf = 0U;
    for (size_t i = 0U; i < 32U; ++i) bsrc[i] = (uint8_t)(i * 5U + 1U);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        blum_goldwasser_d67_encrypt(&key, bsrc, 32U, (uint64_t)(iter + 2), bout, &bxf);
        blum_goldwasser_d67_decrypt(&key, bout, 32U, bxf, bsrc);
        sink += (int64_t)bout[iter & 31U];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("blum_goldwasser_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
