#include "interface.h"
#include <math.h>
#include <string.h>

uint8_t gf256_mul_d1224(uint8_t a, uint8_t b) {
    uint8_t p = 0U;
    for (int i = 0; i < 8; ++i) {
        p ^= (uint8_t)(a & (uint8_t)(-(int32_t)(b & 1U)));
        uint8_t hi = (uint8_t)(-(int32_t)((a >> 7) & 1U));
        a = (uint8_t)((a << 1) ^ (0x1bU & hi));
        b >>= 1;
    }
    return p;
}
uint8_t gf256_inv_d1224(uint8_t a) {
    uint8_t res = 1U, base = a;
    int exp = 254;
    while (exp > 0) {
        if (exp & 1) res = gf256_mul_d1224(res, base);
        base = gf256_mul_d1224(base, base);
        exp >>= 1;
    }
    return res;
}
