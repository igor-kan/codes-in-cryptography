#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t s_rotl(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }
static void s_qr(uint32_t* y0, uint32_t* y1, uint32_t* y2, uint32_t* y3) {
    *y1 ^= s_rotl(*y0 + *y3, 7);
    *y2 ^= s_rotl(*y1 + *y0, 9);
    *y3 ^= s_rotl(*y2 + *y1, 13);
    *y0 ^= s_rotl(*y3 + *y2, 18);
}
void salsa20_core_d1224(const uint32_t in[16], uint32_t out[16]) {
    uint32_t x[16]; memcpy(x, in, sizeof(x));
    for (int r = 0; r < 10; ++r) {
        s_qr(&x[0], &x[4], &x[8], &x[12]);
        s_qr(&x[5], &x[9], &x[13], &x[1]);
        s_qr(&x[10], &x[14], &x[2], &x[6]);
        s_qr(&x[15], &x[3], &x[7], &x[11]);
        s_qr(&x[0], &x[1], &x[2], &x[3]);
        s_qr(&x[5], &x[6], &x[7], &x[4]);
        s_qr(&x[10], &x[11], &x[8], &x[9]);
        s_qr(&x[15], &x[12], &x[13], &x[14]);
    }
    for (int i = 0; i < 16; ++i) out[i] = x[i] + in[i];
}
