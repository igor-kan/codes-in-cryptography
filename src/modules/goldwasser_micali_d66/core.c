#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint64_t goldwasser_micali_mulmod_d66(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)((a * b) % m);
}

static uint64_t goldwasser_micali_powmod_d66(uint64_t base, uint64_t exp, uint64_t m) {
    uint64_t result = 1U % m;
    base %= m;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = goldwasser_micali_mulmod_d66(result, base, m);
        base = goldwasser_micali_mulmod_d66(base, base, m);
        exp >>= 1;
    }
    return result;
}

static uint64_t goldwasser_micali_lcg_d66(uint64_t* state) {
    *state = (*state) * 6364136223846793005ULL + 1442695040888963407ULL;
    return *state;
}

goldwasser_micali_d66_err_t goldwasser_micali_d66_init(goldwasser_micali_d66_key_t* key, uint64_t p, uint64_t q) {
    if (key == NULL) return GOLDWASSER_MICALI_D66_ERR_NULL;
    if (p < 3U || q < 3U || p == q) return GOLDWASSER_MICALI_D66_ERR_INVALID;
    if ((p & 3U) != 3U || (q & 3U) != 3U) return GOLDWASSER_MICALI_D66_ERR_INVALID;
    if (p > 0x7fffffffULL || q > 0x7fffffffULL) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    uint64_t n = p * q;
    if (n < 15U) return GOLDWASSER_MICALI_D66_ERR_OVERFLOW;
    key->n = n;
    key->p = p;
    key->q = q;
    key->z = n - 1U;
    size_t k = 0U;
    uint64_t tmp = n;
    while (tmp != 0U) { k += 1U; tmp >>= 8; }
    key->k = k;
    if (k == 0U || k > 8U) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    return GOLDWASSER_MICALI_D66_OK;
}

goldwasser_micali_d66_err_t goldwasser_micali_d66_encrypt(const goldwasser_micali_d66_key_t* key, const uint8_t* bits, size_t nbits, uint64_t seed, uint8_t* out, size_t out_cap, size_t* outlen) {
    if (key == NULL || bits == NULL || out == NULL || outlen == NULL) return GOLDWASSER_MICALI_D66_ERR_NULL;
    if (key->k == 0U || key->n < 15U) return GOLDWASSER_MICALI_D66_ERR_INVALID;
    if (nbits > GOLDWASSER_MICALI_MAX_BITS_D66) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    if (nbits > out_cap / key->k) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    uint64_t state = seed;
    for (size_t i = 0U; i < nbits; ++i) {
        (void)goldwasser_micali_lcg_d66(&state);
        uint64_t r = (state % (key->n - 1U)) + 1U;
        if ((r % key->p) == 0U) r += 1U;
        if ((r % key->q) == 0U) r += 1U;
        if (r >= key->n) r = 2U;
        uint64_t c = goldwasser_micali_mulmod_d66(r, r, key->n);
        if ((bits[i] & 1U) != 0U) c = goldwasser_micali_mulmod_d66(c, key->z, key->n);
        for (size_t b = 0U; b < key->k; ++b) {
            out[i * key->k + b] = (uint8_t)((c >> (8U * (key->k - 1U - b))) & 0xffU);
        }
    }
    *outlen = nbits * key->k;
    return GOLDWASSER_MICALI_D66_OK;
}

goldwasser_micali_d66_err_t goldwasser_micali_d66_decrypt(const goldwasser_micali_d66_key_t* key, const uint8_t* in, size_t inlen, uint8_t* bits, size_t bits_cap, size_t* nbits) {
    if (key == NULL || in == NULL || bits == NULL || nbits == NULL) return GOLDWASSER_MICALI_D66_ERR_NULL;
    if (key->k == 0U || (inlen % key->k) != 0U) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    size_t count = inlen / key->k;
    if (count > bits_cap) return GOLDWASSER_MICALI_D66_ERR_BOUNDS;
    uint64_t exp = (key->p - 1U) / 2U;
    for (size_t i = 0U; i < count; ++i) {
        uint64_t c = 0U;
        for (size_t b = 0U; b < key->k; ++b) {
            c = (c << 8) | (uint64_t)in[i * key->k + b];
        }
        if (c >= key->n) return GOLDWASSER_MICALI_D66_ERR_INVALID;
        uint64_t leg = goldwasser_micali_powmod_d66(c % key->p, exp, key->p);
        bits[i] = (leg == 1U) ? 0U : 1U;
    }
    *nbits = count;
    return GOLDWASSER_MICALI_D66_OK;
}
