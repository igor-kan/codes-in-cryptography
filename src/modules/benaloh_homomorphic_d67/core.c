#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t benaloh_hm_mulmod_d67(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t benaloh_hm_powmod_d67(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = benaloh_hm_mulmod_d67(result, base, mod);
        base = benaloh_hm_mulmod_d67(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static uint64_t benaloh_hm_gcd_d67(uint64_t a, uint64_t b) {
    while (b != 0U) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int benaloh_hm_is_prime_d67(uint32_t v) {
    if (v < 2U) return 0;
    for (uint32_t d = 2U; d * d <= v; d += 1U) {
        if ((v % d) == 0U) return 0;
    }
    return 1;
}

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_init(benaloh_homomorphic_d67_key_t* key, uint64_t p, uint64_t q, uint32_t r) {
    if (key == NULL) return BENALOH_HOMOMORPHIC_D67_ERR_NULL;
    if (p < 3U || q < 3U || p == q) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    if (r < 2U || r > BENALOH_HOMOMORPHIC_D67_MAX_R) return BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS;
    if (!benaloh_hm_is_prime_d67(r)) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    if (benaloh_hm_gcd_d67(p, q) != 1U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    if (((p - 1U) % (uint64_t)r) != 0U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    uint64_t n = p * q;
    if (n < 15U) return BENALOH_HOMOMORPHIC_D67_ERR_OVERFLOW;
    uint64_t phi = (p - 1U) * (q - 1U);
    if (phi == 0U || (phi % (uint64_t)r) != 0U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    uint64_t er = phi / (uint64_t)r;
    uint64_t g = 2U;
    uint64_t y = 1U;
    int found = 0;
    while (g < n) {
        if (benaloh_hm_gcd_d67(g, n) == 1U) {
            y = benaloh_hm_powmod_d67(g, er, n);
            if (y != 1U) { found = 1; break; }
        }
        g += 1U;
    }
    if (!found) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    uint64_t base = benaloh_hm_powmod_d67(y, er, n);
    if (base == 1U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    key->n = n;
    key->phi = phi;
    key->y = y;
    key->base = base;
    key->r = r;
    return BENALOH_HOMOMORPHIC_D67_OK;
}

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_encrypt(const benaloh_homomorphic_d67_key_t* key, uint32_t msg, uint64_t rnd, uint64_t* out) {
    if (key == NULL || out == NULL) return BENALOH_HOMOMORPHIC_D67_ERR_NULL;
    if (key->r < 2U || key->n < 15U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    if (msg >= key->r) return BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS;
    uint64_t rho = rnd % (key->n - 2U) + 2U;
    unsigned guard = 0U;
    while (benaloh_hm_gcd_d67(rho, key->n) != 1U && guard < 100000U) {
        rho += 1U;
        if (rho >= key->n) rho = 2U;
        guard += 1U;
    }
    if (benaloh_hm_gcd_d67(rho, key->n) != 1U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    uint64_t ym = benaloh_hm_powmod_d67(key->y, (uint64_t)msg, key->n);
    uint64_t rr = benaloh_hm_powmod_d67(rho, (uint64_t)key->r, key->n);
    *out = benaloh_hm_mulmod_d67(ym, rr, key->n);
    return BENALOH_HOMOMORPHIC_D67_OK;
}

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_decrypt(const benaloh_homomorphic_d67_key_t* key, uint64_t cipher, uint32_t* msg) {
    if (key == NULL || msg == NULL) return BENALOH_HOMOMORPHIC_D67_ERR_NULL;
    if (key->r < 2U || key->n < 15U) return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    if (cipher >= key->n) return BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS;
    uint64_t er = key->phi / (uint64_t)key->r;
    uint64_t a = benaloh_hm_powmod_d67(cipher, er, key->n);
    uint64_t cur = 1U % key->n;
    for (uint32_t m = 0U; m < key->r; ++m) {
        if (cur == a) { *msg = m; return BENALOH_HOMOMORPHIC_D67_OK; }
        cur = benaloh_hm_mulmod_d67(cur, key->base, key->n);
    }
    return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
}

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_add(const benaloh_homomorphic_d67_key_t* key, uint64_t c1, uint64_t c2, uint64_t* out) {
    if (key == NULL || out == NULL) return BENALOH_HOMOMORPHIC_D67_ERR_NULL;
    if (c1 >= key->n || c2 >= key->n) return BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS;
    *out = benaloh_hm_mulmod_d67(c1, c2, key->n);
    return BENALOH_HOMOMORPHIC_D67_OK;
}
