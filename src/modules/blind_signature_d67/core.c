#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t blind_signature_mulmod_d67(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t blind_signature_powmod_d67(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = blind_signature_mulmod_d67(result, base, mod);
        base = blind_signature_mulmod_d67(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static uint64_t blind_signature_gcd_d67(uint64_t a, uint64_t b) {
    while (b != 0U) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int64_t blind_signature_modinv_d67(int64_t a, int64_t m) {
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

blind_signature_d67_err_t blind_signature_d67_init(blind_signature_d67_key_t* key, uint64_t p, uint64_t q, uint64_t e) {
    if (key == NULL) return BLIND_SIGNATURE_D67_ERR_NULL;
    if (p < 3U || q < 3U || p == q) return BLIND_SIGNATURE_D67_ERR_INVALID;
    if (e < 3U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    __uint128_t n128 = (__uint128_t)p * (__uint128_t)q;
    if (n128 > (__uint128_t)0x7fffffffffffffffULL) return BLIND_SIGNATURE_D67_ERR_OVERFLOW;
    uint64_t n = (uint64_t)n128;
    uint64_t phi = (p - 1U) * (q - 1U);
    if (phi == 0U) return BLIND_SIGNATURE_D67_ERR_OVERFLOW;
    if (blind_signature_gcd_d67(e, phi) != 1U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    int64_t d = blind_signature_modinv_d67((int64_t)e, (int64_t)phi);
    if (d < 0) return BLIND_SIGNATURE_D67_ERR_INVALID;
    key->n = n;
    key->e = e;
    key->d = (uint64_t)d;
    key->phi = phi;
    return BLIND_SIGNATURE_D67_OK;
}

blind_signature_d67_err_t blind_signature_d67_blind(const blind_signature_d67_key_t* key, uint64_t msg, uint64_t r, uint64_t* blinded) {
    if (key == NULL || blinded == NULL) return BLIND_SIGNATURE_D67_ERR_NULL;
    if (key->n < 15U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    if (msg >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    if (r < 2U || r >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    if (blind_signature_gcd_d67(r, key->n) != 1U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    uint64_t re = blind_signature_powmod_d67(r, key->e, key->n);
    *blinded = blind_signature_mulmod_d67(msg, re, key->n);
    return BLIND_SIGNATURE_D67_OK;
}

blind_signature_d67_err_t blind_signature_d67_sign(const blind_signature_d67_key_t* key, uint64_t blinded, uint64_t* sig) {
    if (key == NULL || sig == NULL) return BLIND_SIGNATURE_D67_ERR_NULL;
    if (key->n < 15U || key->d < 2U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    if (blinded >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    *sig = blind_signature_powmod_d67(blinded, key->d, key->n);
    return BLIND_SIGNATURE_D67_OK;
}

blind_signature_d67_err_t blind_signature_d67_unblind(const blind_signature_d67_key_t* key, uint64_t sig, uint64_t r, uint64_t* out) {
    if (key == NULL || out == NULL) return BLIND_SIGNATURE_D67_ERR_NULL;
    if (key->n < 15U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    if (sig >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    if (r < 2U || r >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    int64_t inv = blind_signature_modinv_d67((int64_t)r, (int64_t)key->n);
    if (inv < 0) return BLIND_SIGNATURE_D67_ERR_INVALID;
    *out = blind_signature_mulmod_d67(sig, (uint64_t)inv, key->n);
    return BLIND_SIGNATURE_D67_OK;
}

blind_signature_d67_err_t blind_signature_d67_verify(const blind_signature_d67_key_t* key, uint64_t msg, uint64_t sig, bool* ok) {
    if (key == NULL || ok == NULL) return BLIND_SIGNATURE_D67_ERR_NULL;
    *ok = false;
    if (key->n < 15U) return BLIND_SIGNATURE_D67_ERR_INVALID;
    if (msg >= key->n || sig >= key->n) return BLIND_SIGNATURE_D67_ERR_BOUNDS;
    *ok = (blind_signature_powmod_d67(sig, key->e, key->n) == msg);
    return BLIND_SIGNATURE_D67_OK;
}
