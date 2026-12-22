#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    two_square_cipher_d72_t cipher;
    two_square_cipher_d72_init(&cipher, "PLAYFAIR", 8U, "EXAMPLE", 7U);
    char bsrc[64];
    char bout[64];
    for (size_t i = 0U; i < 64U; ++i) {
        int v = (int)((i * 7U) % 25U);
        bsrc[i] = (v < 9) ? (char)('A' + v) : (char)('A' + v + 1);
    }
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        two_square_cipher_d72_encrypt(&cipher, bsrc, 64U, bout);
        sink += (int64_t)(unsigned char)bout[iter & 63];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("two_square_cipher_d72 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
