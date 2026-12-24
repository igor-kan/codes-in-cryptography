#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t sm_rol(uint32_t x, int r) { return (x << r) | (x >> (32 - r)); }
static uint32_t sm_ror(uint32_t x, int r) { return (x >> r) | (x << (32 - r)); }
void simon64_expand_d1224(const uint32_t k[4], uint32_t rk[44]) {
    static const uint64_t z3 = 0xfc2ce51207a635dbULL;
    for (int i = 0; i < 4; ++i) rk[i] = k[i];
    for (int i = 4; i < 44; ++i) {
        uint32_t tmp = sm_ror(rk[i - 1], 3) ^ rk[i - 3];
        tmp ^= sm_ror(tmp, 1);
        uint32_t zbit = (uint32_t)((z3 >> ((i - 4) % 62)) & 1ULL);
        rk[i] = (~rk[i - 4]) ^ tmp ^ zbit ^ 3U;
    }
}
void simon64_enc_d1224(uint32_t blk[2], const uint32_t rk[44]) {
    uint32_t x = blk[1], y = blk[0];
    for (int i = 0; i < 44; ++i) {
        uint32_t tmp = x;
        x = y ^ (sm_rol(x, 1) & sm_rol(x, 8)) ^ sm_rol(x, 2) ^ rk[i];
        y = tmp;
    }
    blk[0] = y; blk[1] = x;
}
void simon64_dec_d1224(uint32_t blk[2], const uint32_t rk[44]) {
    uint32_t x = blk[1], y = blk[0];
    for (int i = 43; i >= 0; --i) {
        uint32_t tmp = y;
        y = x ^ (sm_rol(y, 1) & sm_rol(y, 8)) ^ sm_rol(y, 2) ^ rk[i];
        x = tmp;
    }
    blk[0] = y; blk[1] = x;
}
