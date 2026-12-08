#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    blind_signature_d67_key_t key;
    blind_signature_d67_init(&key, 10007ULL, 10039ULL, 65537ULL);
    uint64_t bmsg = 4242ULL;
    uint64_t bb = 0U;
    uint64_t bs = 0U;
    uint64_t bu = 0U;
    bool bok = false;
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        blind_signature_d67_blind(&key, bmsg, 2ULL, &bb);
        blind_signature_d67_sign(&key, bb, &bs);
        blind_signature_d67_unblind(&key, bs, 2ULL, &bu);
        blind_signature_d67_verify(&key, bmsg, bu, &bok);
        sink += (int64_t)(bok ? 1 : 0) + (int64_t)(bu & 0xffU);
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("blind_signature_d67 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
