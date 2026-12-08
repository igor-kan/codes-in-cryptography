#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    adfgvx_cipher_d67_t cipher;
    adfgvx_cipher_d67_init(&cipher, "RADIO", "KEYWORDS");
    const char alpha[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    char bsrc[64];
    char bout[128];
    for (size_t i = 0U; i < 64U; ++i) bsrc[i] = alpha[(i * 7U + 1U) % 36U];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        adfgvx_cipher_d67_encrypt(&cipher, bsrc, 64U, bout);
        sink += (int64_t)(unsigned char)bout[iter & 127];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("adfgvx_cipher_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
