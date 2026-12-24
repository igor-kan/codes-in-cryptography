#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t fp_pow(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1ULL; b %= m;
    while (e > 0) {
        if (e & 1ULL) r = (uint64_t)(((__uint128_t)r * b) % m);
        b = (uint64_t)(((__uint128_t)b * b) % m);
        e >>= 1;
    }
    return r;
}
ec_pt_t ec_add_d1224(ec_pt_t p, ec_pt_t q, uint64_t a, uint64_t mod) {
    if (p.inf) return q;
    if (q.inf) return p;
    if (p.x == q.x && (p.y + q.y) % mod == 0ULL) return (ec_pt_t){0, 0, true};
    uint64_t num, den;
    if (p.x == q.x && p.y == q.y) {
        num = (3ULL * (uint64_t)(((__uint128_t)p.x * p.x) % mod) + a) % mod;
        den = (2ULL * p.y) % mod;
    } else {
        num = (q.y + mod - p.y) % mod;
        den = (q.x + mod - p.x) % mod;
    }
    uint64_t lam = (uint64_t)(((__uint128_t)num * fp_pow(den, mod - 2ULL, mod)) % mod);
    uint64_t rx = ((uint64_t)(((__uint128_t)lam * lam) % mod) + 2ULL * mod - p.x - q.x) % mod;
    uint64_t ry = ((uint64_t)(((__uint128_t)lam * ((p.x + mod - rx) % mod)) % mod) + mod - p.y) % mod;
    return (ec_pt_t){rx, ry, false};
}
ec_pt_t ec_mul_d1224(ec_pt_t p, uint64_t k, uint64_t a, uint64_t mod) {
    ec_pt_t res = {0, 0, true}, cur = p;
    while (k > 0ULL) {
        if (k & 1ULL) res = ec_add_d1224(res, cur, a, mod);
        cur = ec_add_d1224(cur, cur, a, mod);
        k >>= 1;
    }
    return res;
}
