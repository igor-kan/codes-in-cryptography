#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    const uint8_t k[4] = {1,2,3,4}; uint8_t msg[8] = {1,2,3,4,5,6,7,8}, tag[32];
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        msg[0] = (uint8_t)iter;
    hmac_sha256_d1223(k, 4, msg, 8, tag);
    sink = sink + (int64_t)tag[0];
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("hmac_sha256_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
