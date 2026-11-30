#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <math.h>
#include <string.h>

static const uint8_t gost_sbox_d63[8][16] = {
    {4U, 10U, 9U, 2U, 13U, 8U, 0U, 14U, 6U, 11U, 1U, 12U, 7U, 15U, 5U, 3U},
    {14U, 11U, 4U, 12U, 6U, 13U, 15U, 10U, 2U, 3U, 8U, 1U, 0U, 7U, 5U, 9U},
    {5U, 8U, 1U, 13U, 10U, 3U, 4U, 2U, 14U, 15U, 12U, 7U, 6U, 0U, 9U, 11U},
    {7U, 13U, 10U, 1U, 0U, 8U, 9U, 15U, 14U, 4U, 6U, 12U, 11U, 2U, 5U, 3U},
    {6U, 12U, 7U, 1U, 5U, 15U, 13U, 8U, 4U, 10U, 9U, 14U, 0U, 3U, 11U, 2U},
    {4U, 11U, 10U, 0U, 7U, 2U, 1U, 13U, 3U, 6U, 8U, 5U, 9U, 12U, 15U, 14U},
    {13U, 11U, 4U, 1U, 3U, 15U, 5U, 9U, 0U, 10U, 14U, 7U, 6U, 8U, 2U, 12U},
    {1U, 15U, 13U, 0U, 5U, 7U, 10U, 4U, 9U, 2U, 3U, 14U, 6U, 11U, 8U, 12U}
};

static uint32_t gost_load_le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void gost_store_le32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
    p[2] = (uint8_t)((v >> 16) & 0xffU);
    p[3] = (uint8_t)((v >> 24) & 0xffU);
}

static uint32_t gost_rotl32(uint32_t x, unsigned s) {
    return (x << s) | (x >> (32U - s));
}

static uint32_t gost_f(const uint32_t half, const uint32_t key) {
    uint32_t x = half + key;
    uint32_t y = 0U;
    for (unsigned i = 0U; i < 8U; ++i) {
        uint32_t nib = (x >> (4U * i)) & 0xFU;
        y |= (uint32_t)gost_sbox_d63[i][nib] << (4U * i);
    }
    return gost_rotl32(y, 11U);
}

static void gost_crypt(const uint32_t rk[32], const uint8_t in[8], uint8_t out[8], bool decrypt) {
    uint32_t left = gost_load_le32(in);
    uint32_t right = gost_load_le32(in + 4);
    for (unsigned i = 0U; i < GOST_ROUNDS_D63; ++i) {
        uint32_t key = rk[decrypt ? (GOST_ROUNDS_D63 - 1U - i) : i];
        uint32_t next = left ^ gost_f(right, key);
        left = right;
        right = next;
    }
    gost_store_le32(out, right);
    gost_store_le32(out + 4, left);
}

void gost28147_set_key_d63(gost28147_key_d63_t* k, const uint8_t key[32]) {
    if (k == NULL || key == NULL) return;
    uint32_t base[8];
    for (unsigned i = 0U; i < 8U; ++i) {
        base[i] = gost_load_le32(key + 4U * i);
    }
    for (unsigned i = 0U; i < 8U; ++i) {
        k->rk[i] = base[i];
        k->rk[8U + i] = base[i];
        k->rk[16U + i] = base[i];
        k->rk[24U + i] = base[7U - i];
    }
}

void gost28147_encrypt_block_d63(const gost28147_key_d63_t* k, const uint8_t in[8], uint8_t out[8]) {
    if (k == NULL || in == NULL || out == NULL) return;
    gost_crypt(k->rk, in, out, false);
}

void gost28147_decrypt_block_d63(const gost28147_key_d63_t* k, const uint8_t in[8], uint8_t out[8]) {
    if (k == NULL || in == NULL || out == NULL) return;
    gost_crypt(k->rk, in, out, true);
}

void gost28147_ctr_crypt_d63(const gost28147_key_d63_t* k, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len) {
    if (k == NULL || in == NULL || out == NULL) return;
    size_t off = 0U;
    while (off < len) {
        uint64_t counter = nonce + (uint64_t)(off / GOST_BLOCK_BYTES_D63);
        uint8_t ctr[8];
        for (unsigned i = 0U; i < 8U; ++i) {
            ctr[i] = (uint8_t)((counter >> (8U * i)) & 0xffU);
        }
        uint8_t block[8];
        gost28147_encrypt_block_d63(k, ctr, block);
        size_t take = len - off;
        if (take > GOST_BLOCK_BYTES_D63) take = GOST_BLOCK_BYTES_D63;
        for (size_t j = 0U; j < take; ++j) {
            out[off + j] = (uint8_t)(in[off + j] ^ block[j]);
        }
        off += take;
    }
}
