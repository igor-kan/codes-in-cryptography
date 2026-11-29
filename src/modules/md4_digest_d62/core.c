#include "interface.h"
#include <math.h>
#include <string.h>

#define MD4_A 0x67452301U
#define MD4_B 0xefcdab89U
#define MD4_C 0x98badcfeU
#define MD4_D 0x10325476U

static uint32_t md4_rotl(uint32_t x, int c) {
    return (x << c) | (x >> (32 - c));
}

static uint32_t md4_f(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (~x & z);
}

static uint32_t md4_g(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (x & z) | (y & z);
}

static uint32_t md4_h(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static void md4_ff(uint32_t* a, uint32_t b, uint32_t c, uint32_t d, uint32_t x, int s) {
    *a = md4_rotl(*a + md4_f(b, c, d) + x, s);
}

static void md4_gg(uint32_t* a, uint32_t b, uint32_t c, uint32_t d, uint32_t x, int s) {
    *a = md4_rotl(*a + md4_g(b, c, d) + x + 0x5a827999U, s);
}

static void md4_hh(uint32_t* a, uint32_t b, uint32_t c, uint32_t d, uint32_t x, int s) {
    *a = md4_rotl(*a + md4_h(b, c, d) + x + 0x6ed9eba1U, s);
}

static uint32_t md4_load_le(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void md4_store_le(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
    p[2] = (uint8_t)((v >> 16) & 0xffU);
    p[3] = (uint8_t)((v >> 24) & 0xffU);
}

static void md4_compress(uint32_t h[4], const uint8_t block[64]) {
    uint32_t x[16];
    for (int i = 0; i < 16; ++i) {
        x[i] = md4_load_le(block + 4 * i);
    }
    uint32_t a = h[0];
    uint32_t b = h[1];
    uint32_t c = h[2];
    uint32_t d = h[3];
    md4_ff(&a, b, c, d, x[0], 3);
    md4_ff(&d, a, b, c, x[1], 7);
    md4_ff(&c, d, a, b, x[2], 11);
    md4_ff(&b, c, d, a, x[3], 19);
    md4_ff(&a, b, c, d, x[4], 3);
    md4_ff(&d, a, b, c, x[5], 7);
    md4_ff(&c, d, a, b, x[6], 11);
    md4_ff(&b, c, d, a, x[7], 19);
    md4_ff(&a, b, c, d, x[8], 3);
    md4_ff(&d, a, b, c, x[9], 7);
    md4_ff(&c, d, a, b, x[10], 11);
    md4_ff(&b, c, d, a, x[11], 19);
    md4_ff(&a, b, c, d, x[12], 3);
    md4_ff(&d, a, b, c, x[13], 7);
    md4_ff(&c, d, a, b, x[14], 11);
    md4_ff(&b, c, d, a, x[15], 19);
    md4_gg(&a, b, c, d, x[0], 3);
    md4_gg(&d, a, b, c, x[4], 5);
    md4_gg(&c, d, a, b, x[8], 9);
    md4_gg(&b, c, d, a, x[12], 13);
    md4_gg(&a, b, c, d, x[1], 3);
    md4_gg(&d, a, b, c, x[5], 5);
    md4_gg(&c, d, a, b, x[9], 9);
    md4_gg(&b, c, d, a, x[13], 13);
    md4_gg(&a, b, c, d, x[2], 3);
    md4_gg(&d, a, b, c, x[6], 5);
    md4_gg(&c, d, a, b, x[10], 9);
    md4_gg(&b, c, d, a, x[14], 13);
    md4_gg(&a, b, c, d, x[3], 3);
    md4_gg(&d, a, b, c, x[7], 5);
    md4_gg(&c, d, a, b, x[11], 9);
    md4_gg(&b, c, d, a, x[15], 13);
    md4_hh(&a, b, c, d, x[0], 3);
    md4_hh(&d, a, b, c, x[8], 9);
    md4_hh(&c, d, a, b, x[4], 11);
    md4_hh(&b, c, d, a, x[12], 15);
    md4_hh(&a, b, c, d, x[2], 3);
    md4_hh(&d, a, b, c, x[10], 9);
    md4_hh(&c, d, a, b, x[6], 11);
    md4_hh(&b, c, d, a, x[14], 15);
    md4_hh(&a, b, c, d, x[1], 3);
    md4_hh(&d, a, b, c, x[9], 9);
    md4_hh(&c, d, a, b, x[5], 11);
    md4_hh(&b, c, d, a, x[13], 15);
    md4_hh(&a, b, c, d, x[3], 3);
    md4_hh(&d, a, b, c, x[11], 9);
    md4_hh(&c, d, a, b, x[7], 11);
    md4_hh(&b, c, d, a, x[15], 15);
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
}

void md4_init_d62(md4_ctx_d62_t* ctx) {
    if (ctx == NULL) return;
    ctx->h[0] = MD4_A;
    ctx->h[1] = MD4_B;
    ctx->h[2] = MD4_C;
    ctx->h[3] = MD4_D;
    ctx->total = 0ULL;
}

void md4_update_d62(md4_ctx_d62_t* ctx, const uint8_t* data, size_t len) {
    if (ctx == NULL || data == NULL || len == 0U) return;
    size_t index = (size_t)(ctx->total & 63ULL);
    ctx->total += (uint64_t)len;
    size_t part = 64U - index;
    size_t i = 0U;
    if (len >= part) {
        memcpy(ctx->buf + index, data, part);
        md4_compress(ctx->h, ctx->buf);
        for (i = part; i + 64U <= len; i += 64U) {
            md4_compress(ctx->h, data + i);
        }
        index = 0U;
    }
    memcpy(ctx->buf + index, data + i, len - i);
}

void md4_final_d62(md4_ctx_d62_t* ctx, uint8_t out[16]) {
    if (ctx == NULL || out == NULL) return;
    uint64_t bits = ctx->total * 8ULL;
    size_t index = (size_t)(ctx->total & 63ULL);
    ctx->buf[index++] = 0x80U;
    if (index > 56U) {
        while (index < 64U) ctx->buf[index++] = 0U;
        md4_compress(ctx->h, ctx->buf);
        index = 0U;
    }
    while (index < 56U) ctx->buf[index++] = 0U;
    for (unsigned i = 0U; i < 8U; ++i) {
        ctx->buf[56U + i] = (uint8_t)((bits >> (8U * i)) & 0xffU);
    }
    md4_compress(ctx->h, ctx->buf);
    for (unsigned i = 0U; i < 4U; ++i) {
        md4_store_le(out + 4U * i, ctx->h[i]);
    }
}

void md4_digest_d62(const uint8_t* data, size_t len, uint8_t out[16]) {
    if (out == NULL) return;
    md4_ctx_d62_t ctx;
    md4_init_d62(&ctx);
    md4_update_d62(&ctx, data, len);
    md4_final_d62(&ctx, out);
}
