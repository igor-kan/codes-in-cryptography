#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <math.h>
#include <string.h>

static const uint32_t sha_k_d63[64] = {
    0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U, 0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
    0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U, 0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
    0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU, 0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
    0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U, 0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
    0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U, 0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
    0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U, 0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
    0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U, 0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
    0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U, 0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U
};

static uint32_t sha_rotr_d63(uint32_t x, unsigned s) {
    return (x >> s) | (x << (32U - s));
}

static uint32_t sha_load_be_d63(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void sha_store_be_d63(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffU);
    p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU);
    p[3] = (uint8_t)(v & 0xffU);
}

static void sha_compress_d63(uint32_t h[8], const uint8_t block[64]) {
    uint32_t w[64];
    for (unsigned i = 0U; i < 16U; ++i) w[i] = sha_load_be_d63(block + 4U * i);
    for (unsigned i = 16U; i < 64U; ++i) {
        uint32_t s0 = sha_rotr_d63(w[i - 15U], 7U) ^ sha_rotr_d63(w[i - 15U], 18U) ^ (w[i - 15U] >> 3);
        uint32_t s1 = sha_rotr_d63(w[i - 2U], 17U) ^ sha_rotr_d63(w[i - 2U], 19U) ^ (w[i - 2U] >> 10);
        w[i] = w[i - 16U] + s0 + w[i - 7U] + s1;
    }
    uint32_t a = h[0];
    uint32_t b = h[1];
    uint32_t c = h[2];
    uint32_t d = h[3];
    uint32_t e = h[4];
    uint32_t f = h[5];
    uint32_t g = h[6];
    uint32_t hh = h[7];
    for (unsigned i = 0U; i < 64U; ++i) {
        uint32_t s1 = sha_rotr_d63(e, 6U) ^ sha_rotr_d63(e, 11U) ^ sha_rotr_d63(e, 25U);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = hh + s1 + ch + sha_k_d63[i] + w[i];
        uint32_t s0 = sha_rotr_d63(a, 2U) ^ sha_rotr_d63(a, 13U) ^ sha_rotr_d63(a, 22U);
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
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += hh;
}

static void sha_init_d63(sha256_ctx_d63_t* ctx) {
    static const uint32_t iv[8] = {
        0x6a09e667U, 0xbb67ae85U, 0x3c6ef372U, 0xa54ff53aU,
        0x510e527fU, 0x9b05688cU, 0x1f83d9abU, 0x5be0cd19U
    };
    memcpy(ctx->h, iv, sizeof iv);
    ctx->total = 0ULL;
    memset(ctx->buf, 0, sizeof ctx->buf);
}

static void sha_update_d63(sha256_ctx_d63_t* ctx, const uint8_t* data, size_t len) {
    if (len == 0U) return;
    size_t index = (size_t)(ctx->total & 63ULL);
    ctx->total += (uint64_t)len;
    size_t part = 64U - index;
    size_t i = 0U;
    if (len >= part) {
        memcpy(ctx->buf + index, data, part);
        sha_compress_d63(ctx->h, ctx->buf);
        for (i = part; i + 64U <= len; i += 64U) {
            sha_compress_d63(ctx->h, data + i);
        }
        index = 0U;
    }
    memcpy(ctx->buf + index, data + i, len - i);
}

static void sha_final_d63(sha256_ctx_d63_t* ctx, uint8_t out[32]) {
    uint64_t bits = ctx->total * 8ULL;
    size_t index = (size_t)(ctx->total & 63ULL);
    ctx->buf[index] = 0x80U;
    index += 1U;
    if (index > 56U) {
        while (index < 64U) {
            ctx->buf[index] = 0U;
            index += 1U;
        }
        sha_compress_d63(ctx->h, ctx->buf);
        index = 0U;
    }
    while (index < 56U) {
        ctx->buf[index] = 0U;
        index += 1U;
    }
    for (unsigned i = 0U; i < 8U; ++i) {
        ctx->buf[56U + i] = (uint8_t)((bits >> (8U * (7U - i))) & 0xffU);
    }
    sha_compress_d63(ctx->h, ctx->buf);
    for (unsigned i = 0U; i < 8U; ++i) {
        sha_store_be_d63(out + 4U * i, ctx->h[i]);
    }
}

void sha256_d63(const uint8_t* data, size_t len, uint8_t out[32]) {
    if (out == NULL) return;
    sha256_ctx_d63_t ctx;
    sha_init_d63(&ctx);
    sha_update_d63(&ctx, data, len);
    sha_final_d63(&ctx, out);
}

static void lamport_derive_d63(uint64_t seed, uint32_t index, uint8_t out[32]) {
    uint8_t input[16];
    for (unsigned i = 0U; i < 8U; ++i) input[i] = (uint8_t)((seed >> (8U * i)) & 0xffU);
    for (unsigned i = 0U; i < 4U; ++i) input[8U + i] = (uint8_t)((index >> (8U * i)) & 0xffU);
    for (unsigned i = 12U; i < 16U; ++i) input[i] = (uint8_t)(0xa5U ^ i);
    sha256_d63(input, 16U, out);
}

static bool ct_equal_d63(const uint8_t* a, const uint8_t* b, size_t n) {
    uint8_t diff = 0U;
    for (size_t i = 0U; i < n; ++i) diff |= (uint8_t)(a[i] ^ b[i]);
    return diff == 0U;
}

void lamport_keygen_d63(lamport_sk_d63_t* sk, lamport_pk_d63_t* pk, uint64_t seed) {
    if (sk == NULL || pk == NULL) return;
    for (uint32_t i = 0U; i < LAMPORT_COMPONENTS_D63; ++i) {
        lamport_derive_d63(seed, i, sk->sk[i]);
        sha256_d63(sk->sk[i], 32U, pk->pk[i]);
    }
}

void lamport_sign_d63(const lamport_sk_d63_t* sk, const uint8_t* msg, size_t len, lamport_sig_d63_t* sig) {
    if (sk == NULL || sig == NULL || (msg == NULL && len != 0U)) return;
    memset(sig, 0, sizeof *sig);
    uint8_t digest[32];
    sha256_d63(msg, len, digest);
    for (uint32_t i = 0U; i < LAMPORT_BITS_D63; ++i) {
        uint32_t bit = (uint32_t)((digest[i >> 3] >> (7U - (i & 7U))) & 1U);
        uint32_t index = 2U * i + bit;
        memcpy(sig->sig[index], sk->sk[index], 32U);
    }
}

bool lamport_verify_d63(const lamport_pk_d63_t* pk, const uint8_t* msg, size_t len, const lamport_sig_d63_t* sig) {
    if (pk == NULL || sig == NULL || (msg == NULL && len != 0U)) return false;
    uint8_t digest[32];
    sha256_d63(msg, len, digest);
    for (uint32_t i = 0U; i < LAMPORT_BITS_D63; ++i) {
        uint32_t bit = (uint32_t)((digest[i >> 3] >> (7U - (i & 7U))) & 1U);
        uint32_t index = 2U * i + bit;
        uint8_t computed[32];
        sha256_d63(sig->sig[index], 32U, computed);
        if (!ct_equal_d63(computed, pk->pk[index], 32U)) return false;
    }
    return true;
}
