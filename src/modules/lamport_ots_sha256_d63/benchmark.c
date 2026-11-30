#include "interface.h"
#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec t0, t1;
    lamport_sk_d63_t bsk;
    lamport_pk_d63_t bpk;
    lamport_sig_d63_t bsig;
    uint8_t bmsg[16];
    for (size_t i = 0U; i < 16U; ++i) bmsg[i] = (uint8_t)(i * 19U + 7U);
    lamport_keygen_d63(&bsk, &bpk, 0x1122334455667788ULL);
    lamport_sign_d63(&bsk, bmsg, sizeof bmsg, &bsig);
    timespec_get(&t0, TIME_UTC);
    volatile int64_t sink = 0;
    for (int iter = 0; iter < 500; ++iter) {
        sink += lamport_verify_d63(&bpk, bmsg, sizeof bmsg, &bsig) ? 1 : 0;
    }
    timespec_get(&t1, TIME_UTC);
    double us = (double)(t1.tv_sec - t0.tv_sec) * 1e6 + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-3;
    printf("lamport_ots_sha256_d63 us=%.1f sink=%lld\n", us, (long long)sink);
    return 0;
}
