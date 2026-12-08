#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t chaum_pedersen_mulmod_d67(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t chaum_pedersen_powmod_d67(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = chaum_pedersen_mulmod_d67(result, base, mod);
        base = chaum_pedersen_mulmod_d67(base, base, mod);
        exp >>= 1;
    }
    return result;
}

chaum_pedersen_d67_err_t chaum_pedersen_d67_init(chaum_pedersen_d67_key_t* key, uint64_t p, uint64_t g, uint64_t t, uint64_t w) {
    if (key == NULL) return CHAUM_PEDERSEN_D67_ERR_NULL;
    if (p < 5U || g < 2U || g >= p) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    if (t < 1U || t >= p - 1U) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    if (w < 1U || w >= p - 1U) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    uint64_t x = chaum_pedersen_powmod_d67(g, t, p);
    uint64_t h = chaum_pedersen_powmod_d67(g, w, p);
    uint64_t y = chaum_pedersen_powmod_d67(x, w, p);
    key->p = p;
    key->g = g;
    key->x = x;
    key->h = h;
    key->y = y;
    key->w = w % (p - 1U);
    key->order = p - 1U;
    return CHAUM_PEDERSEN_D67_OK;
}

chaum_pedersen_d67_err_t chaum_pedersen_d67_prove(const chaum_pedersen_d67_key_t* key, uint64_t r, uint64_t c, uint64_t* a, uint64_t* b, uint64_t* s) {
    if (key == NULL || a == NULL || b == NULL || s == NULL) return CHAUM_PEDERSEN_D67_ERR_NULL;
    uint64_t order = key->order;
    if (order < 2U || key->x == 0U) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    uint64_t rr = r % order;
    uint64_t cc = c % order;
    uint64_t ww = key->w % order;
    *a = chaum_pedersen_powmod_d67(key->g, rr, key->p);
    *b = chaum_pedersen_powmod_d67(key->x, rr, key->p);
    *s = (rr + cc * ww) % order;
    return CHAUM_PEDERSEN_D67_OK;
}

chaum_pedersen_d67_err_t chaum_pedersen_d67_verify(const chaum_pedersen_d67_key_t* key, uint64_t a, uint64_t b, uint64_t c, uint64_t s, bool* ok) {
    if (key == NULL || ok == NULL) return CHAUM_PEDERSEN_D67_ERR_NULL;
    *ok = false;
    if (key->p < 5U) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    if (a >= key->p || b >= key->p || s >= key->p) return CHAUM_PEDERSEN_D67_ERR_INVALID;
    uint64_t cc = c % key->order;
    uint64_t lhs1 = chaum_pedersen_powmod_d67(key->g, s, key->p);
    uint64_t rhs1 = chaum_pedersen_mulmod_d67(a, chaum_pedersen_powmod_d67(key->h, cc, key->p), key->p);
    uint64_t lhs2 = chaum_pedersen_powmod_d67(key->x, s, key->p);
    uint64_t rhs2 = chaum_pedersen_mulmod_d67(b, chaum_pedersen_powmod_d67(key->y, cc, key->p), key->p);
    *ok = (lhs1 == rhs1 && lhs2 == rhs2);
    return CHAUM_PEDERSEN_D67_OK;
}
