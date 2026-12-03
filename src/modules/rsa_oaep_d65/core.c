#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint64_t rsa_gcd_d65(uint64_t a, uint64_t b) {
    while (b != 0U) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int64_t rsa_modinv_d65(int64_t a, int64_t m) {
    __int128 t = 0;
    __int128 newt = 1;
    __int128 r = m;
    __int128 newr = a % m;
    if (newr < 0) newr += m;
    while (newr != 0) {
        __int128 q = r / newr;
        __int128 tmp = t - q * newt;
        t = newt;
        newt = tmp;
        tmp = r - q * newr;
        r = newr;
        newr = tmp;
    }
    if (r != 1) return -1;
    if (t < 0) t += m;
    return (int64_t)t;
}

static uint64_t rsa_mulmod_d65(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t rsa_powmod_d65(uint64_t base, uint64_t exp, uint64_t m) {
    uint64_t result = 1U % m;
    base %= m;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = rsa_mulmod_d65(result, base, m);
        base = rsa_mulmod_d65(base, base, m);
        exp >>= 1;
    }
    return result;
}

static uint16_t rsa_hash16_d65(const uint8_t* data, size_t len) {
    uint32_t h = 2166136261U;
    for (size_t i = 0U; i < len; ++i) {
        h ^= (uint32_t)data[i];
        h *= 16777619U;
    }
    h ^= h >> 16;
    h *= 0x7feb352dU;
    h ^= h >> 15;
    h *= 0x846ca68bU;
    h ^= h >> 16;
    return (uint16_t)(h & 0xffffU);
}

static void rsa_mgf1_d65(const uint8_t* seed, size_t seedlen, uint8_t* mask, size_t masklen) {
    if (seed == NULL || mask == NULL || seedlen + 4U > 32U) return;
    uint8_t buf[32];
    size_t off = 0U;
    uint32_t counter = 0U;
    while (off < masklen) {
        memcpy(buf, seed, seedlen);
        buf[seedlen] = (uint8_t)((counter >> 24) & 0xffU);
        buf[seedlen + 1U] = (uint8_t)((counter >> 16) & 0xffU);
        buf[seedlen + 2U] = (uint8_t)((counter >> 8) & 0xffU);
        buf[seedlen + 3U] = (uint8_t)(counter & 0xffU);
        uint16_t h = rsa_hash16_d65(buf, seedlen + 4U);
        mask[off++] = (uint8_t)((h >> 8) & 0xffU);
        if (off < masklen) mask[off++] = (uint8_t)(h & 0xffU);
        counter += 1U;
    }
}

static uint64_t rsa_os2ip_d65(const uint8_t* in, size_t k) {
    uint64_t m = 0U;
    for (size_t i = 0U; i < k; ++i) m = (m << 8) | (uint64_t)in[i];
    return m;
}

static void rsa_i2osp_d65(uint8_t* out, size_t k, uint64_t value) {
    for (size_t i = 0U; i < k; ++i) {
        out[k - 1U - i] = (uint8_t)((value >> (8U * i)) & 0xffU);
    }
}

rsa_oaep_d65_err_t rsa_oaep_d65_init(rsa_oaep_d65_t* key, uint64_t p, uint64_t q, uint64_t e) {
    if (key == NULL) return RSA_OAEP_D65_ERR_NULL;
    if (p < 3U || q < 3U || e < 3U) return RSA_OAEP_D65_ERR_INVALID;
    if (((p & 1U) == 0U) || ((q & 1U) == 0U)) return RSA_OAEP_D65_ERR_INVALID;
    __uint128_t n128 = (__uint128_t)p * (__uint128_t)q;
    if (n128 >= ((__uint128_t)1 << 63)) return RSA_OAEP_D65_ERR_OVERFLOW;
    __uint128_t phi128 = (__uint128_t)(p - 1U) * (__uint128_t)(q - 1U);
    if (phi128 >= ((__uint128_t)1 << 63)) return RSA_OAEP_D65_ERR_OVERFLOW;
    uint64_t phi = (uint64_t)phi128;
    if (rsa_gcd_d65(e, phi) != 1U) return RSA_OAEP_D65_ERR_INVALID;
    int64_t d = rsa_modinv_d65((int64_t)e, (int64_t)phi);
    if (d < 0) return RSA_OAEP_D65_ERR_INVALID;
    uint64_t n = (uint64_t)n128;
    key->n = n;
    key->e = e;
    key->d = (uint64_t)d;
    key->k = 0U;
    uint64_t tmp = n;
    while (tmp != 0U) {
        key->k += 1U;
        tmp >>= 8;
    }
    if (key->k < (2U * RSA_OAEP_HASH_BYTES_D65 + 2U)) return RSA_OAEP_D65_ERR_BOUNDS;
    return RSA_OAEP_D65_OK;
}

rsa_oaep_d65_err_t rsa_oaep_d65_encrypt(const rsa_oaep_d65_t* key, const uint8_t* msg, size_t mlen, const uint8_t seed[RSA_OAEP_HASH_BYTES_D65], uint8_t* out, size_t out_cap) {
    if (key == NULL || msg == NULL || seed == NULL || out == NULL) return RSA_OAEP_D65_ERR_NULL;
    if (out_cap < key->k) return RSA_OAEP_D65_ERR_BOUNDS;
    size_t hlen = RSA_OAEP_HASH_BYTES_D65;
    size_t dblen = key->k - hlen - 1U;
    if (mlen > dblen - hlen - 1U) return RSA_OAEP_D65_ERR_BOUNDS;
    uint8_t db[16];
    uint8_t dbmask[16];
    uint8_t seedmask[RSA_OAEP_HASH_BYTES_D65];
    uint8_t em[16];
    memset(db, 0, sizeof(db));
    uint16_t lhash = rsa_hash16_d65(NULL, 0U);
    db[0] = (uint8_t)((lhash >> 8) & 0xffU);
    db[1] = (uint8_t)(lhash & 0xffU);
    size_t pslen = dblen - hlen - 1U - mlen;
    for (size_t i = 0U; i < pslen; ++i) db[hlen + i] = 0U;
    db[hlen + pslen] = 0x01U;
    memcpy(db + hlen + pslen + 1U, msg, mlen);
    rsa_mgf1_d65(seed, hlen, dbmask, dblen);
    for (size_t i = 0U; i < dblen; ++i) db[i] ^= dbmask[i];
    rsa_mgf1_d65(db, dblen, seedmask, hlen);
    memset(em, 0, sizeof(em));
    em[0] = 0U;
    for (size_t i = 0U; i < hlen; ++i) em[1U + i] = (uint8_t)(seed[i] ^ seedmask[i]);
    for (size_t i = 0U; i < dblen; ++i) em[1U + hlen + i] = db[i];
    uint64_t m = rsa_os2ip_d65(em, key->k);
    if (m >= key->n) return RSA_OAEP_D65_ERR_INVALID;
    uint64_t c = rsa_powmod_d65(m, key->e, key->n);
    rsa_i2osp_d65(out, key->k, c);
    return RSA_OAEP_D65_OK;
}

rsa_oaep_d65_err_t rsa_oaep_d65_decrypt(const rsa_oaep_d65_t* key, const uint8_t* in, size_t inlen, uint8_t* out, size_t out_cap, size_t* outlen) {
    if (key == NULL || in == NULL || out == NULL || outlen == NULL) return RSA_OAEP_D65_ERR_NULL;
    if (inlen != key->k) return RSA_OAEP_D65_ERR_BOUNDS;
    uint64_t c = rsa_os2ip_d65(in, inlen);
    if (c >= key->n) return RSA_OAEP_D65_ERR_INVALID;
    uint64_t m = rsa_powmod_d65(c, key->d, key->n);
    uint8_t em[16];
    memset(em, 0, sizeof(em));
    rsa_i2osp_d65(em, key->k, m);
    if (em[0] != 0x00U) return RSA_OAEP_D65_ERR_INVALID;
    size_t hlen = RSA_OAEP_HASH_BYTES_D65;
    size_t dblen = key->k - hlen - 1U;
    const uint8_t* masked_seed = em + 1U;
    const uint8_t* masked_db = em + 1U + hlen;
    uint8_t seed[2];
    uint8_t seedmask[2];
    uint8_t db[16];
    uint8_t dbmask[16];
    rsa_mgf1_d65(masked_db, dblen, seedmask, hlen);
    for (size_t i = 0U; i < hlen; ++i) seed[i] = (uint8_t)(masked_seed[i] ^ seedmask[i]);
    rsa_mgf1_d65(seed, hlen, dbmask, dblen);
    for (size_t i = 0U; i < dblen; ++i) db[i] = (uint8_t)(masked_db[i] ^ dbmask[i]);
    uint16_t lhash = rsa_hash16_d65(NULL, 0U);
    if (db[0] != (uint8_t)((lhash >> 8) & 0xffU)) return RSA_OAEP_D65_ERR_INVALID;
    if (db[1] != (uint8_t)(lhash & 0xffU)) return RSA_OAEP_D65_ERR_INVALID;
    size_t pos = hlen;
    while (pos < dblen && db[pos] == 0x00U) pos += 1U;
    if (pos >= dblen || db[pos] != 0x01U) return RSA_OAEP_D65_ERR_INVALID;
    pos += 1U;
    size_t mlen = dblen - pos;
    if (out_cap < mlen) return RSA_OAEP_D65_ERR_BOUNDS;
    memcpy(out, db + pos, mlen);
    *outlen = mlen;
    return RSA_OAEP_D65_OK;
}
