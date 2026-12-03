#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint32_t sm3_iv_d65[8] = {
    0x7380166fU, 0x4914b2b9U, 0x172442d7U, 0xda8a0600U,
    0xa96f30bcU, 0x163138aaU, 0xe38dee4dU, 0xb0fb0e4eU
};

static uint32_t sm3_rol_d65(uint32_t x, unsigned n) {
    unsigned r = n & 31U;
    if (r == 0U) return x;
    return (x << r) | (x >> (32U - r));
}

static uint32_t sm3_p0_d65(uint32_t x) {
    return x ^ sm3_rol_d65(x, 9U) ^ sm3_rol_d65(x, 17U);
}

static uint32_t sm3_p1_d65(uint32_t x) {
    return x ^ sm3_rol_d65(x, 15U) ^ sm3_rol_d65(x, 23U);
}

static uint32_t sm3_load_be32_d65(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void sm3_store_be32_d65(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffU);
    p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU);
    p[3] = (uint8_t)(v & 0xffU);
}

static void sm3_compress_d65(uint32_t v[8], const uint8_t block[SM3_BLOCK_D65]) {
    uint32_t w[68];
    uint32_t w1[64];
    for (unsigned i = 0U; i < 16U; ++i) w[i] = sm3_load_be32_d65(block + 4U * i);
    for (unsigned j = 16U; j < 68U; ++j) {
        uint32_t t = w[j - 16U] ^ w[j - 9U] ^ sm3_rol_d65(w[j - 3U], 15U);
        w[j] = sm3_p1_d65(t) ^ sm3_rol_d65(w[j - 13U], 7U) ^ w[j - 6U];
    }
    for (unsigned j = 0U; j < 64U; ++j) w1[j] = w[j] ^ w[j + 4U];
    uint32_t a = v[0], b = v[1], c = v[2], d = v[3];
    uint32_t e = v[4], f = v[5], g = v[6], h = v[7];
    for (unsigned j = 0U; j < 64U; ++j) {
        uint32_t tj = (j < 16U) ? 0x79cc4519U : 0x7a879d8aU;
        uint32_t ss1 = sm3_rol_d65(sm3_rol_d65(a, 12U) + e + sm3_rol_d65(tj, j), 7U);
        uint32_t ss2 = ss1 ^ sm3_rol_d65(a, 12U);
        uint32_t ff = (j < 16U) ? (a ^ b ^ c) : ((a & b) | (a & c) | (b & c));
        uint32_t gg = (j < 16U) ? (e ^ f ^ g) : ((e & f) | ((~e) & g));
        uint32_t tt1 = ff + d + ss2 + w1[j];
        uint32_t tt2 = gg + h + ss1 + w[j];
        d = c;
        c = sm3_rol_d65(b, 9U);
        b = a;
        a = tt1;
        h = g;
        g = sm3_rol_d65(f, 19U);
        f = e;
        e = sm3_p0_d65(tt2);
    }
    v[0] ^= a; v[1] ^= b; v[2] ^= c; v[3] ^= d;
    v[4] ^= e; v[5] ^= f; v[6] ^= g; v[7] ^= h;
}

void sm3_init_d65(sm3_ctx_d65_t* ctx) {
    if (ctx == NULL) return;
    memcpy(ctx->v, sm3_iv_d65, sizeof(ctx->v));
    memset(ctx->buf, 0, sizeof(ctx->buf));
    ctx->buflen = 0U;
    ctx->total = 0U;
}

void sm3_update_d65(sm3_ctx_d65_t* ctx, const uint8_t* data, size_t len) {
    if (ctx == NULL || (data == NULL && len != 0U)) return;
    ctx->total += (uint64_t)len;
    while (len > 0U) {
        size_t need = SM3_BLOCK_D65 - ctx->buflen;
        size_t take = (len < need) ? len : need;
        memcpy(ctx->buf + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == SM3_BLOCK_D65) {
            sm3_compress_d65(ctx->v, ctx->buf);
            ctx->buflen = 0U;
        }
    }
}

void sm3_final_d65(sm3_ctx_d65_t* ctx, uint8_t out[SM3_DIGEST_D65]) {
    if (ctx == NULL || out == NULL) return;
    uint64_t bits = ctx->total * 8ULL;
    ctx->buf[ctx->buflen++] = 0x80U;
    if (ctx->buflen > 56U) {
        while (ctx->buflen < SM3_BLOCK_D65) ctx->buf[ctx->buflen++] = 0U;
        sm3_compress_d65(ctx->v, ctx->buf);
        ctx->buflen = 0U;
    }
    while (ctx->buflen < 56U) ctx->buf[ctx->buflen++] = 0U;
    for (unsigned i = 0U; i < 8U; ++i) {
        ctx->buf[56U + i] = (uint8_t)((bits >> (8U * (7U - i))) & 0xffU);
    }
    sm3_compress_d65(ctx->v, ctx->buf);
    for (unsigned i = 0U; i < 8U; ++i) sm3_store_be32_d65(out + 4U * i, ctx->v[i]);
}

void sm3_hash_d65(const uint8_t* data, size_t len, uint8_t out[SM3_DIGEST_D65]) {
    if (out == NULL) return;
    sm3_ctx_d65_t ctx;
    sm3_init_d65(&ctx);
    sm3_update_d65(&ctx, data, len);
    sm3_final_d65(&ctx, out);
}
