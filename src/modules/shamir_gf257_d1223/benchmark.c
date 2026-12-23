#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    const int poly[3] = {123, 55, 77};
    sss_share_t sub[3] = {{1, sss_eval_d1223(poly,3,1)},{3, sss_eval_d1223(poly,3,3)},{5, sss_eval_d1223(poly,3,5)}};
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink = sink + sss_recover_d1223(sub, 3);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("shamir_gf257_d1223 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
