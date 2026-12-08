#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint64_t guillou_quisquater_mulmod_d66(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t guillou_quisquater_powmod_d66(uint64_t base, uint64_t exp, uint64_t m) {
    uint64_t result = 1U % m;
    base %= m;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = guillou_quisquater_mulmod_d66(result, base, m);
        base = guillou_quisquater_mulmod_d66(base, base, m);
        exp >>= 1;
    }
    return result;
}

static uint64_t guillou_quisquater_gcd_d66(uint64_t a, uint64_t b) {
    while (b != 0U) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int64_t guillou_quisquater_modinv_d66(int64_t a, int64_t m) {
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

static uint32_t guillou_quisquater_hash_d66(const uint8_t* msg, size_t mlen, uint64_t t, size_t k) {
    uint32_t h = GUILLOU_QUISQUATER_HASH_INIT_D66;
    for (size_t i = 0U; i < mlen; ++i) {
        h ^= (uint32_t)msg[i];
        h *= GUILLOU_QUISQUATER_HASH_PRIME_D66;
    }
    for (size_t i = 0U; i < k; ++i) {
        uint8_t b = (uint8_t)((t >> (8U * (k - 1U - i))) & 0xffU);
        h ^= (uint32_t)b;
        h *= GUILLOU_QUISQUATER_HASH_PRIME_D66;
    }
    return h;
}

guillou_quisquater_d66_err_t guillou_quisquater_d66_keygen(guillou_quisquater_d66_key_t* key, uint64_t p, uint64_t q, uint64_t e, uint64_t seed) {
    if (key == NULL) return GUILLOU_QUISQUATER_D66_ERR_NULL;
    if (p < 3U || q < 3U || p == q || e < 3U) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    if (p > 0xffffffffULL || q > 0xffffffffULL) return GUILLOU_QUISQUATER_D66_ERR_BOUNDS;
    __uint128_t n128 = (__uint128_t)p * (__uint128_t)q;
    if (n128 > (__uint128_t)0x7fffffffffffffffULL) return GUILLOU_QUISQUATER_D66_ERR_OVERFLOW;
    uint64_t n = (uint64_t)n128;
    uint64_t s = (seed % (n - 1U)) + 1U;
    unsigned guard = 0U;
    while (guillou_quisquater_gcd_d66(s, n) != 1U && guard < 1000000U) {
        s = (s % (n - 1U)) + 1U;
        guard += 1U;
    }
    if (guillou_quisquater_gcd_d66(s, n) != 1U) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    int64_t sinv = guillou_quisquater_modinv_d66((int64_t)s, (int64_t)n);
    if (sinv < 0) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    uint64_t v = guillou_quisquater_powmod_d66((uint64_t)sinv, e, n);
    key->n = n;
    key->e = e;
    key->v = v;
    key->s = s;
    size_t k = 0U;
    uint64_t tmp = n;
    while (tmp != 0U) { k += 1U; tmp >>= 8; }
    key->k = k;
    return GUILLOU_QUISQUATER_D66_OK;
}

guillou_quisquater_d66_err_t guillou_quisquater_d66_sign(const guillou_quisquater_d66_key_t* key, const uint8_t* msg, size_t mlen, uint64_t seed, uint64_t* c_out, uint64_t* z_out) {
    if (key == NULL || msg == NULL || c_out == NULL || z_out == NULL) return GUILLOU_QUISQUATER_D66_ERR_NULL;
    if (key->n < 15U || key->e < 3U || key->k == 0U) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    uint64_t state = seed * 6364136223846793005ULL + 1442695040888963407ULL;
    uint64_t r = (state % (key->n - 1U)) + 1U;
    if (r >= key->n) r = 1U;
    uint64_t t = guillou_quisquater_powmod_d66(r, key->e, key->n);
    uint32_t h = guillou_quisquater_hash_d66(msg, mlen, t, key->k);
    uint64_t c = (uint64_t)h % key->e;
    uint64_t sc = guillou_quisquater_powmod_d66(key->s, c, key->n);
    uint64_t z = (uint64_t)(((__uint128_t)r * (__uint128_t)sc) % (__uint128_t)key->n);
    *c_out = c;
    *z_out = z;
    return GUILLOU_QUISQUATER_D66_OK;
}

guillou_quisquater_d66_err_t guillou_quisquater_d66_verify(const guillou_quisquater_d66_key_t* key, const uint8_t* msg, size_t mlen, uint64_t c, uint64_t z, bool* ok) {
    if (key == NULL || msg == NULL || ok == NULL) return GUILLOU_QUISQUATER_D66_ERR_NULL;
    *ok = false;
    if (key->n < 15U || key->e < 3U || key->k == 0U) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    if (c >= key->e || z >= key->n) return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    uint64_t ze = guillou_quisquater_powmod_d66(z, key->e, key->n);
    uint64_t vc = guillou_quisquater_powmod_d66(key->v, c, key->n);
    uint64_t t = (uint64_t)(((__uint128_t)ze * (__uint128_t)vc) % (__uint128_t)key->n);
    uint32_t h = guillou_quisquater_hash_d66(msg, mlen, t, key->k);
    uint64_t c2 = (uint64_t)h % key->e;
    *ok = (c2 == c);
    return GUILLOU_QUISQUATER_D66_OK;
}
