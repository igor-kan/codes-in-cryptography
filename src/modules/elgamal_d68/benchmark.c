#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    elgamal_d68_key_t key;
    elgamal_d68_init(&key, 1000003ULL, 2ULL, 12345ULL);
    elgamal_d68_cipher_t bct;
    uint64_t brt = 0U;
    uint64_t bmsg = 777ULL;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        elgamal_d68_encrypt(&key, bmsg, (uint64_t)(iter + 1), &bct);
        elgamal_d68_decrypt(&key, &bct, &brt);
        sink += (int64_t)(brt & 0xffffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("elgamal_d68 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
