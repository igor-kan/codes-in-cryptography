#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    playfair_square_d63_t bsq;
    playfair_set_key_d63(&bsq, "CRYPTOGRAPHY");
    const char bplain[33] = "THEQUICKBROWNFOXJUMPSOVERTHE";
    char bout[96];
    size_t blen = 0U;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        (void)playfair_encrypt_d63(&bsq, bplain, bout, sizeof bout, &blen);
        sink += (int64_t)bout[iter % blen];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("playfair_digraph_d63 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
