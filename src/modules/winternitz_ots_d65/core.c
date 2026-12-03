#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint32_t wots_k256_d65[64] = {
    0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,
    0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,
    0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,
    0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,
    0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,
    0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,
    0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,
    0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U
};

static uint32_t wots_ror_d65(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32U - n));
}

static uint32_t wots_load_be32_d65(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void wots_store_be32_d65(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffU);
    p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU);
    p[3] = (uint8_t)(v & 0xffU);
}

static void wots_compress_d65(uint32_t h[8], const uint8_t block[64]) {
    uint32_t w[64];
    for (unsigned i = 0U; i < 16U; ++i) w[i] = wots_load_be32_d65(block + 4U * i);
    for (unsigned i = 16U; i < 64U; ++i) {
        uint32_t s0 = wots_ror_d65(w[i - 15U], 7U) ^ wots_ror_d65(w[i - 15U], 18U) ^ (w[i - 15U] >> 3);
        uint32_t s1 = wots_ror_d65(w[i - 2U], 17U) ^ wots_ror_d65(w[i - 2U], 19U) ^ (w[i - 2U] >> 10);
        w[i] = w[i - 16U] + s0 + w[i - 7U] + s1;
    }
    uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
    uint32_t e = h[4], f = h[5], g = h[6], hh = h[7];
    for (unsigned i = 0U; i < 64U; ++i) {
        uint32_t s1 = wots_ror_d65(e, 6U) ^ wots_ror_d65(e, 11U) ^ wots_ror_d65(e, 25U);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = hh + s1 + ch + wots_k256_d65[i] + w[i];
        uint32_t s0 = wots_ror_d65(a, 2U) ^ wots_ror_d65(a, 13U) ^ wots_ror_d65(a, 22U);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = s0 + maj;
        hh = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d;
    h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
}

static void wots_sha256_d65(const uint8_t* data, size_t len, uint8_t out[WOTS_N_D65]) {
    uint32_t h[8] = {
        0x6a09e667U,0xbb67ae85U,0x3c6ef372U,0xa54ff53aU,
        0x510e527fU,0x9b05688cU,0x1f83d9abU,0x5be0cd19U
    };
    uint64_t total = len;
    while (len >= 64U) {
        wots_compress_d65(h, data);
        data += 64U;
        len -= 64U;
    }
    uint8_t block[64];
    memset(block, 0, sizeof(block));
    for (size_t i = 0U; i < len; ++i) block[i] = data[i];
    block[len] = 0x80U;
    if (len >= 56U) {
        wots_compress_d65(h, block);
        memset(block, 0, sizeof(block));
    }
    uint64_t bits = total * 8ULL;
    for (unsigned i = 0U; i < 8U; ++i) {
        block[56U + i] = (uint8_t)((bits >> (8U * (7U - i))) & 0xffU);
    }
    wots_compress_d65(h, block);
    for (unsigned i = 0U; i < 8U; ++i) wots_store_be32_d65(out + 4U * i, h[i]);
}

static void wots_chain_d65(const uint8_t in[WOTS_N_D65], unsigned steps, uint8_t out[WOTS_N_D65]) {
    uint8_t tmp[WOTS_N_D65];
    memcpy(tmp, in, WOTS_N_D65);
    for (unsigned i = 0U; i < steps; ++i) {
        wots_sha256_d65(tmp, WOTS_N_D65, out);
        memcpy(tmp, out, WOTS_N_D65);
    }
    if (steps == 0U) memcpy(out, in, WOTS_N_D65);
}

static void wots_digits_d65(const uint8_t* msg, size_t mlen, uint8_t digits[WOTS_LEN_D65]) {
    uint8_t digest[WOTS_N_D65];
    wots_sha256_d65(msg, mlen, digest);
    for (unsigned i = 0U; i < 8U; ++i) {
        digits[2U * i] = (uint8_t)(digest[i] >> 4);
        digits[2U * i + 1U] = (uint8_t)(digest[i] & 0x0fU);
    }
    uint32_t checksum = 0U;
    for (unsigned i = 0U; i < 16U; ++i) checksum += (uint32_t)(15U - digits[i]);
    digits[16] = (uint8_t)((checksum >> 4) & 0x0fU);
    digits[17] = (uint8_t)(checksum & 0x0fU);
}

void wots_keygen_d65(wots_key_d65_t* key, const uint8_t seed[WOTS_N_D65]) {
    if (key == NULL || seed == NULL) return;
    uint8_t buf[WOTS_N_D65 + 1U];
    memcpy(buf, seed, WOTS_N_D65);
    for (unsigned i = 0U; i < WOTS_LEN_D65; ++i) {
        buf[WOTS_N_D65] = (uint8_t)i;
        wots_sha256_d65(buf, WOTS_N_D65 + 1U, key->sk[i]);
        wots_chain_d65(key->sk[i], 15U, key->pk[i]);
    }
}

void wots_sign_d65(const wots_key_d65_t* key, const uint8_t* msg, size_t mlen, wots_sig_d65_t sig) {
    if (key == NULL || msg == NULL || sig == NULL) return;
    uint8_t digits[WOTS_LEN_D65];
    wots_digits_d65(msg, mlen, digits);
    for (unsigned i = 0U; i < WOTS_LEN_D65; ++i) {
        wots_chain_d65(key->sk[i], (unsigned)digits[i], sig[i]);
    }
}

int wots_verify_d65(const wots_key_d65_t* key, const uint8_t* msg, size_t mlen, const wots_sig_d65_t sig) {
    if (key == NULL || msg == NULL || sig == NULL) return 0;
    uint8_t digits[WOTS_LEN_D65];
    wots_digits_d65(msg, mlen, digits);
    for (unsigned i = 0U; i < WOTS_LEN_D65; ++i) {
        uint8_t y[WOTS_N_D65];
        wots_chain_d65(sig[i], (unsigned)(15U - digits[i]), y);
        if (memcmp(y, key->pk[i], WOTS_N_D65) != 0) return 0;
    }
    return 1;
}
