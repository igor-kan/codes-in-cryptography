#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    bifid_square_d63_t bsq;
    bifid_set_key_d63(&bsq, "PERIODIC");
    char bout[16];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        bifid_encrypt_d63(&bsq, "FRACTIONATED", 12U, 4U, bout, sizeof bout);
        sink += (int64_t)bout[iter % 12];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("bifid_period_d63 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
