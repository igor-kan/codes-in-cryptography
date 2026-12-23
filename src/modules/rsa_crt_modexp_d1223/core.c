#include "interface.h"
#include <math.h>
#include <string.h>

uint64_t mod_pow_g_d1223(uint64_t b, uint64_t e, uint64_t mod) {
    uint64_t r = 1ULL; b %= mod;
    while (e > 0ULL) {
        if (e & 1ULL) r = (uint64_t)(((__uint128_t)r * b) % mod);
        b = (uint64_t)(((__uint128_t)b * b) % mod);
        e >>= 1;
    }
    return r;
}
uint64_t crt_pow_d1223(uint64_t m, uint64_t d, uint64_t p, uint64_t q, uint64_t qinv) {
    uint64_t m1 = mod_pow_g_d1223(m % p, d % (p - 1ULL), p);
    uint64_t m2 = mod_pow_g_d1223(m % q, d % (q - 1ULL), q);
    uint64_t diff = (m1 + p - (m2 % p)) % p;
    uint64_t h = (uint64_t)(((__uint128_t)qinv * diff) % p);
    return m2 + h * q;
}
