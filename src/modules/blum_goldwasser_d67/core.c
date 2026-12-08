#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t bg_mulmod_d67(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t bg_powmod_d67(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = bg_mulmod_d67(result, base, mod);
        base = bg_mulmod_d67(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static uint64_t bg_gcd_d67(uint64_t a, uint64_t b) {
    while (b != 0U) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int64_t bg_modinv_d67(int64_t a, int64_t m) {
    int64_t t = 0;
    int64_t newt = 1;
    int64_t r = m;
    int64_t newr = a % m;
    if (newr < 0) newr += m;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt;
        t = newt;
        newt = tmp;
        tmp = r - q * newr;
        r = newr;
        newr = tmp;
    }
    if (r != 1) return -1;
    if (t < 0) t += m;
    return t;
}

static int bg_crt_d67(uint64_t xp, uint64_t xq, uint64_t p, uint64_t q, uint64_t* out) {
    int64_t inv = bg_modinv_d67((int64_t)(p % q), (int64_t)q);
    if (inv < 0) return 0;
    int64_t diff = (int64_t)(xq % q) - (int64_t)(xp % q);
    diff %= (int64_t)q;
    if (diff < 0) diff += (int64_t)q;
    uint64_t k = bg_mulmod_d67((uint64_t)diff, (uint64_t)inv, q);
    *out = xp + p * k;
    return 1;
}

blum_goldwasser_d67_err_t blum_goldwasser_d67_init(blum_goldwasser_d67_key_t* key, uint64_t p, uint64_t q) {
    if (key == NULL) return BLUM_GOLDWASSER_D67_ERR_NULL;
    if (p < 3U || q < 3U || p == q) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    if ((p & 3U) != 3U || (q & 3U) != 3U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    if (bg_gcd_d67(p, q) != 1U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    __uint128_t n128 = (__uint128_t)p * (__uint128_t)q;
    if (n128 > (__uint128_t)0xffffffffffffffffULL) return BLUM_GOLDWASSER_D67_ERR_OVERFLOW;
    uint64_t n = (uint64_t)n128;
    if (n < 15U) return BLUM_GOLDWASSER_D67_ERR_OVERFLOW;
    key->n = n;
    key->p = p;
    key->q = q;
    return BLUM_GOLDWASSER_D67_OK;
}

blum_goldwasser_d67_err_t blum_goldwasser_d67_encrypt(const blum_goldwasser_d67_key_t* key, const uint8_t* in, size_t len, uint64_t seed, uint8_t* out, uint64_t* xout) {
    if (key == NULL || in == NULL || out == NULL || xout == NULL) return BLUM_GOLDWASSER_D67_ERR_NULL;
    if (key->n < 15U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    uint64_t n = key->n;
    uint64_t s = seed % (n - 1U) + 1U;
    unsigned guard = 0U;
    while (bg_gcd_d67(s, n) != 1U && guard < n) {
        s += 1U;
        if (s >= n) s = 1U;
        guard += 1U;
    }
    if (bg_gcd_d67(s, n) != 1U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    uint64_t x = bg_mulmod_d67(s, s, n);
    for (size_t i = 0U; i < len; ++i) {
        uint8_t ks = 0U;
        for (unsigned b = 0U; b < 8U; ++b) {
            x = bg_mulmod_d67(x, x, n);
            ks = (uint8_t)((ks << 1) | (uint8_t)(x & 1U));
        }
        out[i] = (uint8_t)(in[i] ^ ks);
    }
    *xout = x;
    return BLUM_GOLDWASSER_D67_OK;
}

blum_goldwasser_d67_err_t blum_goldwasser_d67_decrypt(const blum_goldwasser_d67_key_t* key, const uint8_t* in, size_t len, uint64_t xfinal, uint8_t* out) {
    if (key == NULL || in == NULL || out == NULL) return BLUM_GOLDWASSER_D67_ERR_NULL;
    if (key->n < 15U || key->p < 3U || key->q < 3U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    if (xfinal >= key->n) return BLUM_GOLDWASSER_D67_ERR_BOUNDS;
    uint64_t p = key->p;
    uint64_t q = key->q;
    uint64_t n = key->n;
    if ((xfinal % p) == 0U || (xfinal % q) == 0U) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    uint64_t ap = (p + 1U) / 4U;
    uint64_t aq = (q + 1U) / 4U;
    uint64_t bits = (uint64_t)len * 8U;
    uint64_t ep = bg_powmod_d67(ap, bits, p - 1U);
    uint64_t eq = bg_powmod_d67(aq, bits, q - 1U);
    uint64_t xp = bg_powmod_d67(xfinal % p, ep, p);
    uint64_t xq = bg_powmod_d67(xfinal % q, eq, q);
    uint64_t x = 0U;
    if (!bg_crt_d67(xp, xq, p, q, &x)) return BLUM_GOLDWASSER_D67_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        uint8_t ks = 0U;
        for (unsigned b = 0U; b < 8U; ++b) {
            x = bg_mulmod_d67(x, x, n);
            ks = (uint8_t)((ks << 1) | (uint8_t)(x & 1U));
        }
        out[i] = (uint8_t)(in[i] ^ ks);
    }
    return BLUM_GOLDWASSER_D67_OK;
}
