#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    uint64_t s[5] = {10, 20, 30, 40, 50};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        ascon_p12_d1223(s);
    sink = sink + (int64_t)(s[0] ^ s[4]);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("ascon_perm_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
