#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    hill_key_d64_t key;
    int32_t mat[9] = {1, 2, 3, 0, 1, 4, 5, 6, 0};
    hill_set_key_d64(&key, mat);
    uint8_t bsrc[9] = {'H','E','L','L','O','W','O','R','L'};
    uint8_t bout[9];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        hill_encrypt_block_d64(&key, bsrc, bout, 9U);
        sink += (int64_t)bout[iter % 9];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("hill_cipher_mod26_d64 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
