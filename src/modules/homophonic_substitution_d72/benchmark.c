#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    homophonic_substitution_d72_t cipher;
    homophonic_substitution_d72_init(&cipher, "KEYWORD", 7U);
    char bsrc[64];
    char bout[128];
    size_t bol = 0U;
    for (size_t i = 0U; i < 64U; ++i) bsrc[i] = (char)('A' + (char)((i * 5U) % 26U));
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        bol = 0U;
        sink += (int64_t)homophonic_substitution_d72_encrypt(&cipher, bsrc, 64U, bout, &bol);
        sink += (int64_t)bol;
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("homophonic_substitution_d72 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
