#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint8_t groestl_gf_mul_d64(uint8_t a, uint8_t b) {
    uint8_t p = 0U;
    for (unsigned i = 0U; i < 8U; ++i) {
        if ((b & 1U) != 0U) p ^= a;
        uint8_t hi = (uint8_t)(a & 0x80U);
        a = (uint8_t)(a << 1);
        if (hi != 0U) a ^= 0x1bU;
        b = (uint8_t)(b >> 1);
    }
    return p;
}

static uint8_t groestl_gf_pow_d64(uint8_t a, unsigned e) {
    uint8_t r = 1U;
    while (e != 0U) {
        if ((e & 1U) != 0U) r = groestl_gf_mul_d64(r, a);
        a = groestl_gf_mul_d64(a, a);
        e >>= 1;
    }
    return r;
}

static uint8_t groestl_sbox_d64(uint8_t x) {
    uint8_t inv = (x == 0U) ? 0U : groestl_gf_pow_d64(x, 254U);
    uint8_t y = inv;
    y ^= (uint8_t)((inv << 1) | (inv >> 7));
    y ^= (uint8_t)((inv << 2) | (inv >> 6));
    y ^= (uint8_t)((inv << 3) | (inv >> 5));
    y ^= (uint8_t)((inv << 4) | (inv >> 4));
    y ^= 0x63U;
    return y;
}

static void groestl_shift_d64(uint8_t st[GROESTL_BLOCK_D64], const unsigned shift[8]) {
    uint8_t tmp[GROESTL_BLOCK_D64];
    memcpy(tmp, st, GROESTL_BLOCK_D64);
    for (unsigned r = 0U; r < 8U; ++r) {
        for (unsigned c = 0U; c < 8U; ++c) st[c * 8U + r] = tmp[((c + shift[r]) % 8U) * 8U + r];
    }
}

static void groestl_mix_d64(uint8_t st[GROESTL_BLOCK_D64]) {
    static const uint8_t first[8] = {2U, 2U, 3U, 4U, 5U, 3U, 5U, 7U};
    uint8_t tmp[GROESTL_BLOCK_D64];
    memcpy(tmp, st, GROESTL_BLOCK_D64);
    for (unsigned col = 0U; col < 8U; ++col) {
        for (unsigned row = 0U; row < 8U; ++row) {
            uint8_t acc = 0U;
            for (unsigned k = 0U; k < 8U; ++k) {
                uint8_t coef = first[(k + 8U - row) % 8U];
                acc ^= groestl_gf_mul_d64(coef, tmp[col * 8U + k]);
            }
            st[col * 8U + row] = acc;
        }
    }
}

static void groestl_perm_d64(uint8_t st[GROESTL_BLOCK_D64], bool q) {
    static const unsigned shift_p[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    static const unsigned shift_q[8] = {1U, 3U, 5U, 7U, 0U, 2U, 4U, 6U};
    for (unsigned round = 0U; round < 10U; ++round) {
        for (unsigned c = 0U; c < 8U; ++c) {
            if (!q) {
                st[c * 8U] ^= (uint8_t)(((c << 4) ^ round) & 0xffU);
            } else {
                st[c * 8U + 7U] ^= (uint8_t)(((c << 4) ^ 0xffU ^ round) & 0xffU);
            }
        }
        for (unsigned i = 0U; i < GROESTL_BLOCK_D64; ++i) st[i] = groestl_sbox_d64(st[i]);
        groestl_shift_d64(st, q ? shift_q : shift_p);
        groestl_mix_d64(st);
    }
}

static void groestl_compress_d64(uint8_t h[GROESTL_BLOCK_D64], const uint8_t block[GROESTL_BLOCK_D64]) {
    uint8_t p[GROESTL_BLOCK_D64];
    uint8_t q[GROESTL_BLOCK_D64];
    for (unsigned i = 0U; i < GROESTL_BLOCK_D64; ++i) {
        p[i] = (uint8_t)(h[i] ^ block[i]);
        q[i] = block[i];
    }
    groestl_perm_d64(p, false);
    groestl_perm_d64(q, true);
    for (unsigned i = 0U; i < GROESTL_BLOCK_D64; ++i) h[i] ^= (uint8_t)(p[i] ^ q[i]);
}

void groestl256_init_d64(groestl256_ctx_d64_t* ctx) {
    if (ctx == NULL) return;
    memset(ctx, 0, sizeof(*ctx));
}

void groestl256_update_d64(groestl256_ctx_d64_t* ctx, const uint8_t* data, size_t len) {
    if (ctx == NULL || data == NULL) return;
    ctx->total += (uint64_t)len;
    while (len > 0U) {
        size_t need = GROESTL_BLOCK_D64 - ctx->buflen;
        size_t take = (len < need) ? len : need;
        memcpy(ctx->buf + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == GROESTL_BLOCK_D64) {
            groestl_compress_d64(ctx->h, ctx->buf);
            ctx->buflen = 0U;
        }
    }
}

void groestl256_final_d64(groestl256_ctx_d64_t* ctx, uint8_t out[GROESTL_DIGEST_D64]) {
    if (ctx == NULL || out == NULL) return;
    uint64_t bits = ctx->total * 8ULL;
    ctx->buf[ctx->buflen++] = 0x80U;
    if (ctx->buflen > 56U) {
        while (ctx->buflen < GROESTL_BLOCK_D64) ctx->buf[ctx->buflen++] = 0U;
        groestl_compress_d64(ctx->h, ctx->buf);
        ctx->buflen = 0U;
    }
    while (ctx->buflen < 56U) ctx->buf[ctx->buflen++] = 0U;
    for (unsigned i = 0U; i < 8U; ++i) ctx->buf[56U + i] = (uint8_t)((bits >> (8U * (7U - i))) & 0xffU);
    groestl_compress_d64(ctx->h, ctx->buf);
    for (unsigned i = 0U; i < GROESTL_DIGEST_D64; ++i) out[i] = ctx->h[32U + i];
}

void groestl256_hash_d64(const uint8_t* data, size_t len, uint8_t out[GROESTL_DIGEST_D64]) {
    if (out == NULL) return;
    groestl256_ctx_d64_t ctx;
    groestl256_init_d64(&ctx);
    groestl256_update_d64(&ctx, data, len);
    groestl256_final_d64(&ctx, out);
}
