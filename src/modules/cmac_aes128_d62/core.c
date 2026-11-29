#include "interface.h"
#include <math.h>
#include <string.h>

static uint8_t aes_mul(uint8_t a, uint8_t b) {
    uint8_t p = 0U;
    for (int i = 0; i < 8; ++i) {
        if ((b & 1U) != 0U) p ^= a;
        uint8_t hi = (uint8_t)(a & 0x80U);
        a = (uint8_t)(a << 1);
        if (hi != 0U) a ^= 0x1bU;
        b >>= 1;
    }
    return p;
}

static uint8_t aes_rotl8(uint8_t x, int s) {
    return (uint8_t)((x << s) | (x >> (8 - s)));
}

static void aes_build_sbox(uint8_t sbox[256]) {
    for (int x = 0; x < 256; ++x) {
        uint8_t inv = 0U;
        if (x != 0) {
            for (int y = 1; y < 256; ++y) {
                if (aes_mul((uint8_t)x, (uint8_t)y) == 1U) {
                    inv = (uint8_t)y;
                    break;
                }
            }
        }
        sbox[x] = (uint8_t)(inv ^ aes_rotl8(inv, 1) ^ aes_rotl8(inv, 2)
                            ^ aes_rotl8(inv, 3) ^ aes_rotl8(inv, 4) ^ 0x63U);
    }
}

static void aes_expand_key(const uint8_t key[16], const uint8_t sbox[256], uint8_t rk[176]) {
    memcpy(rk, key, 16U);
    uint8_t rcon = 1U;
    for (int i = 16; i < 176; i += 4) {
        uint8_t t0 = rk[i - 4];
        uint8_t t1 = rk[i - 3];
        uint8_t t2 = rk[i - 2];
        uint8_t t3 = rk[i - 1];
        if ((i % 16) == 0) {
            uint8_t tmp = t0;
            t0 = (uint8_t)(sbox[t1] ^ rcon);
            t1 = sbox[t2];
            t2 = sbox[t3];
            t3 = sbox[tmp];
            rcon = (uint8_t)((rcon << 1) ^ (((rcon & 0x80U) != 0U) ? 0x1bU : 0x00U));
        }
        rk[i] = (uint8_t)(rk[i - 16] ^ t0);
        rk[i + 1] = (uint8_t)(rk[i - 15] ^ t1);
        rk[i + 2] = (uint8_t)(rk[i - 14] ^ t2);
        rk[i + 3] = (uint8_t)(rk[i - 13] ^ t3);
    }
}

static uint8_t aes_xtime(uint8_t x) {
    return (uint8_t)((x << 1) ^ (((x & 0x80U) != 0U) ? 0x1bU : 0x00U));
}

static void aes_shift_rows(uint8_t s[16]) {
    uint8_t t[16];
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            t[r + 4 * c] = s[r + 4 * ((c + r) & 3)];
        }
    }
    memcpy(s, t, 16U);
}

static void aes_mix_columns(uint8_t s[16]) {
    for (int c = 0; c < 4; ++c) {
        uint8_t a0 = s[4 * c];
        uint8_t a1 = s[4 * c + 1];
        uint8_t a2 = s[4 * c + 2];
        uint8_t a3 = s[4 * c + 3];
        s[4 * c] = (uint8_t)(aes_xtime(a0) ^ aes_xtime(a1) ^ a1 ^ a2 ^ a3);
        s[4 * c + 1] = (uint8_t)(a0 ^ aes_xtime(a1) ^ aes_xtime(a2) ^ a2 ^ a3);
        s[4 * c + 2] = (uint8_t)(a0 ^ a1 ^ aes_xtime(a2) ^ aes_xtime(a3) ^ a3);
        s[4 * c + 3] = (uint8_t)(aes_xtime(a0) ^ a0 ^ a1 ^ a2 ^ aes_xtime(a3));
    }
}

static void aes_encrypt_with(const uint8_t rk[176], const uint8_t sbox[256],
                             const uint8_t in[16], uint8_t out[16]) {
    uint8_t s[16];
    memcpy(s, in, 16U);
    for (int i = 0; i < 16; ++i) s[i] ^= rk[i];
    for (int round = 1; round < 10; ++round) {
        for (int i = 0; i < 16; ++i) s[i] = sbox[s[i]];
        aes_shift_rows(s);
        aes_mix_columns(s);
        for (int i = 0; i < 16; ++i) s[i] ^= rk[16 * round + i];
    }
    for (int i = 0; i < 16; ++i) s[i] = sbox[s[i]];
    aes_shift_rows(s);
    for (int i = 0; i < 16; ++i) s[i] ^= rk[160 + i];
    memcpy(out, s, 16U);
}

void aes128_encrypt_block_d62(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint8_t sbox[256];
    uint8_t rk[176];
    aes_build_sbox(sbox);
    aes_expand_key(key, sbox, rk);
    aes_encrypt_with(rk, sbox, in, out);
}

static void cmac_double(const uint8_t in[16], uint8_t out[16]) {
    uint8_t carry = (uint8_t)(in[0] >> 7);
    for (int i = 0; i < 15; ++i) {
        out[i] = (uint8_t)((in[i] << 1) | (in[i + 1] >> 7));
    }
    out[15] = (uint8_t)((in[15] << 1) ^ (carry != 0U ? 0x87U : 0x00U));
}

bool cmac_aes128_init_d62(cmac_aes128_ctx_d62_t* ctx, const uint8_t key[16]) {
    if (ctx == NULL || key == NULL) return false;
    aes_build_sbox(ctx->sbox);
    aes_expand_key(key, ctx->sbox, ctx->rk);
    uint8_t zero[16] = {0U};
    uint8_t l[16];
    aes_encrypt_with(ctx->rk, ctx->sbox, zero, l);
    cmac_double(l, ctx->k1);
    cmac_double(ctx->k1, ctx->k2);
    return true;
}

bool cmac_aes128_d62(const cmac_aes128_ctx_d62_t* ctx, const uint8_t* msg, size_t len, uint8_t tag[16]) {
    if (ctx == NULL || tag == NULL || (msg == NULL && len != 0U)) return false;
    uint8_t x[16] = {0U};
    uint8_t last[16];
    size_t blocks = (len + 15U) / 16U;
    if (len == 0U) {
        memset(last, 0, 16U);
        last[0] = 0x80U;
        for (int i = 0; i < 16; ++i) last[i] ^= ctx->k2[i];
        blocks = 1U;
    } else if ((len % 16U) == 0U) {
        memcpy(last, msg + len - 16U, 16U);
        for (int i = 0; i < 16; ++i) last[i] ^= ctx->k1[i];
    } else {
        size_t tail = len % 16U;
        memset(last, 0, 16U);
        memcpy(last, msg + len - tail, tail);
        last[tail] = 0x80U;
        for (int i = 0; i < 16; ++i) last[i] ^= ctx->k2[i];
    }
    uint8_t tmp[16];
    for (size_t b = 0; b + 1U < blocks; ++b) {
        for (int i = 0; i < 16; ++i) x[i] ^= msg[16U * b + (size_t)i];
        aes_encrypt_with(ctx->rk, ctx->sbox, x, tmp);
        memcpy(x, tmp, 16U);
    }
    for (int i = 0; i < 16; ++i) x[i] ^= last[i];
    aes_encrypt_with(ctx->rk, ctx->sbox, x, tmp);
    memcpy(tag, tmp, 16U);
    return true;
}
