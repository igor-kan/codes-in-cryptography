#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    beaufort_cipher_d71_t cipher;
    beaufort_cipher_d71_init(&cipher, "FORTIFICATION", 13U);
    char bsrc[64];
    char bout[64];
    for (size_t i = 0U; i < 64U; ++i) bsrc[i] = (char)('A' + (char)((i * 11U) % 26U));
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        beaufort_cipher_d71_encrypt(&cipher, bsrc, 64U, bout);
        sink += (int64_t)(unsigned char)bout[iter & 63];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("beaufort_cipher_d71 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
