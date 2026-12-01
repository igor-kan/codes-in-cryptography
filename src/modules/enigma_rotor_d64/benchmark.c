#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    enigma_d64_t e;
    uint8_t plug[2] = {0U, 5U};
    enigma_init_d64(&e, plug, 1U);
    enigma_reset_d64(&e, 0U, 0U, 0U);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink += (int64_t)enigma_encrypt_char_d64(&e, 'A' + (int)(iter % 26));
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("enigma_rotor_d64 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
