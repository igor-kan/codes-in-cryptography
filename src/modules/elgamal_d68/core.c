#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t elgamal_mulmod_d68(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t elgamal_powmod_d68(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = elgamal_mulmod_d68(result, base, mod);
        base = elgamal_mulmod_d68(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static int64_t elgamal_modinv_d68(int64_t a, int64_t m) {
    int64_t t = 0;
    int64_t newt = 1;
    int64_t r = m;
    int64_t newr = a % m;
    if (newr < 0) newr += m;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tr = r - q * newr;
        r = newr;
        newr = tr;
        int64_t tt = t - q * newt;
        t = newt;
        newt = tt;
    }
    if (r != 1) return -1;
    if (t < 0) t += m;
    return t;
}

static int elgamal_is_prime_d68(uint64_t n) {
    if (n < 2U) return 0;
    if ((n & 1U) == 0U) return (n == 2U) ? 1 : 0;
    for (uint64_t d = 3U; d * d <= n; d += 2U) {
        if ((n % d) == 0U) return 0;
    }
    return 1;
}

elgamal_d68_err_t elgamal_d68_init(elgamal_d68_key_t* key, uint64_t p, uint64_t g, uint64_t x) {
    if (key == NULL) return ELGAMAL_D68_ERR_NULL;
    if (p < 7U || p > 1000000000ULL) return ELGAMAL_D68_ERR_BOUNDS;
    if (!elgamal_is_prime_d68(p)) return ELGAMAL_D68_ERR_INVALID;
    if (g < 2U || g >= p) return ELGAMAL_D68_ERR_BOUNDS;
    if (x < 1U || x >= p - 1U) return ELGAMAL_D68_ERR_BOUNDS;
    key->p = p;
    key->g = g;
    key->x = x;
    key->h = elgamal_powmod_d68(g, x, p);
    if (key->h < 2U || key->h >= p) return ELGAMAL_D68_ERR_INVARIANT;
    return ELGAMAL_D68_OK;
}

elgamal_d68_err_t elgamal_d68_encrypt(const elgamal_d68_key_t* key, uint64_t msg, uint64_t k, elgamal_d68_cipher_t* out) {
    if (key == NULL || out == NULL) return ELGAMAL_D68_ERR_NULL;
    if (key->p < 7U) return ELGAMAL_D68_ERR_INVALID;
    if (msg < 1U || msg >= key->p) return ELGAMAL_D68_ERR_BOUNDS;
    if (k < 1U || k >= key->p - 1U) return ELGAMAL_D68_ERR_BOUNDS;
    out->c1 = elgamal_powmod_d68(key->g, k, key->p);
    out->c2 = elgamal_mulmod_d68(msg, elgamal_powmod_d68(key->h, k, key->p), key->p);
    return ELGAMAL_D68_OK;
}

elgamal_d68_err_t elgamal_d68_decrypt(const elgamal_d68_key_t* key, const elgamal_d68_cipher_t* in, uint64_t* msg) {
    if (key == NULL || in == NULL || msg == NULL) return ELGAMAL_D68_ERR_NULL;
    if (key->p < 7U) return ELGAMAL_D68_ERR_INVALID;
    if (in->c1 < 1U || in->c1 >= key->p) return ELGAMAL_D68_ERR_BOUNDS;
    if (in->c2 < 1U || in->c2 >= key->p) return ELGAMAL_D68_ERR_BOUNDS;
    uint64_t s = elgamal_powmod_d68(in->c1, key->x, key->p);
    int64_t inv = elgamal_modinv_d68((int64_t)s, (int64_t)key->p);
    if (inv < 0) return ELGAMAL_D68_ERR_INVALID;
    *msg = elgamal_mulmod_d68(in->c2, (uint64_t)inv, key->p);
    return ELGAMAL_D68_OK;
}
