#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    guillou_quisquater_d66_key_t key;
    guillou_quisquater_d66_keygen(&key, 10007ULL, 10009ULL, 65537ULL, 555ULL);
    uint8_t bmsg[3] = {1U,2U,3U};
    uint64_t bc = 0U;
    uint64_t bz = 0U;
    bool bok = false;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        guillou_quisquater_d66_sign(&key, bmsg, 3U, (uint64_t)(iter + 1), &bc, &bz);
        guillou_quisquater_d66_verify(&key, bmsg, 3U, bc, bz, &bok);
        sink += (int64_t)(bok ? 1 : 0) + (int64_t)(bz & 0xffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("guillou_quisquater_d66 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
