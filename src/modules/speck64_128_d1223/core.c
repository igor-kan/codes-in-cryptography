#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t sp_ror(uint32_t x, int r) { return (x >> r) | (x << (32 - r)); }
static uint32_t sp_rol(uint32_t x, int r) { return (x << r) | (x >> (32 - r)); }
void speck64_expand_d1223(const uint32_t k[4], uint32_t rk[27]) {
    uint32_t b = k[0], a[3] = {k[1], k[2], k[3]};
    rk[0] = b;
    for (int i = 0; i < 26; ++i) {
        a[i % 3] = (sp_ror(a[i % 3], 8) + b) ^ (uint32_t)i;
        b = sp_rol(b, 3) ^ a[i % 3];
        rk[i + 1] = b;
    }
}
void speck64_enc_d1223(uint32_t ct[2], const uint32_t rk[27]) {
    uint32_t x = ct[1], y = ct[0];
    for (int i = 0; i < 27; ++i) {
        x = (sp_ror(x, 8) + y) ^ rk[i];
        y = sp_rol(y, 3) ^ x;
    }
    ct[0] = y; ct[1] = x;
}
void speck64_dec_d1223(uint32_t pt[2], const uint32_t rk[27]) {
    uint32_t x = pt[1], y = pt[0];
    for (int i = 26; i >= 0; --i) {
        y = sp_ror(y ^ x, 3);
        x = sp_rol((x ^ rk[i]) - y, 8);
    }
    pt[0] = y; pt[1] = x;
}
