#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    bazeries_cipher_d73_t cipher;
    bazeries_cipher_d73_init(&cipher, "KEYWORD", 7U, "3142", 4U);
    char bsrc[40];
    char bout[80];
    for (size_t i = 0U; i < 40U; ++i) {
        int v = (int)((i * 7U) % 25U);
        bsrc[i] = (v < 9) ? (char)('A' + v) : (char)('A' + v + 1);
    }
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        bazeries_cipher_d73_encrypt(&cipher, bsrc, 40U, bout);
        sink += (int64_t)(unsigned char)bout[iter % 80];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("bazeries_cipher_d73 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
