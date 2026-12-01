#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint32_t simeck64_rotl_d64(uint32_t x, unsigned r) {
    return (x << r) | (x >> (32U - r));
}

static uint32_t simeck64_f_d64(uint32_t x) {
    return (simeck64_rotl_d64(x, 1U) & simeck64_rotl_d64(x, 5U)) ^ x;
}

static uint32_t simeck64_load_le32_d64(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void simeck64_store_le32_d64(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
    p[2] = (uint8_t)((v >> 16) & 0xffU);
    p[3] = (uint8_t)((v >> 24) & 0xffU);
}

void simeck64_set_key_d64(simeck64_key_d64_t* key, const uint8_t master[16]) {
    if (key == NULL || master == NULL) return;
    uint32_t k[4];
    for (unsigned i = 0U; i < 4U; ++i) k[i] = simeck64_load_le32_d64(master + 4U * i);
    for (unsigned r = 0U; r < SIMECK64_ROUNDS_D64; ++r) {
        key->rk[r] = k[0];
        uint32_t t = simeck64_f_d64(k[1]) ^ k[3] ^ (uint32_t)(r + 1U);
        k[0] = k[1];
        k[1] = k[2];
        k[2] = k[3];
        k[3] = t;
    }
}

void simeck64_encrypt_block_d64(const simeck64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint32_t x = simeck64_load_le32_d64(in);
    uint32_t y = simeck64_load_le32_d64(in + 4);
    for (unsigned r = 0U; r < SIMECK64_ROUNDS_D64; ++r) {
        uint32_t t = simeck64_f_d64(x) ^ y ^ key->rk[r];
        y = x;
        x = t;
    }
    simeck64_store_le32_d64(out, x);
    simeck64_store_le32_d64(out + 4, y);
}

void simeck64_decrypt_block_d64(const simeck64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint32_t x = simeck64_load_le32_d64(in);
    uint32_t y = simeck64_load_le32_d64(in + 4);
    for (int r = (int)SIMECK64_ROUNDS_D64 - 1; r >= 0; --r) {
        uint32_t y_old = x ^ simeck64_f_d64(y) ^ key->rk[r];
        x = y;
        y = y_old;
    }
    simeck64_store_le32_d64(out, x);
    simeck64_store_le32_d64(out + 4, y);
}

void simeck64_ctr_crypt_d64(const simeck64_key_d64_t* key, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || in == NULL || out == NULL) return;
    size_t off = 0U;
    while (off < len) {
        uint64_t counter = nonce + (uint64_t)(off / SIMECK64_BLOCK_BYTES_D64);
        uint8_t ctr[8];
        for (unsigned i = 0U; i < 8U; ++i) ctr[i] = (uint8_t)((counter >> (8U * i)) & 0xffU);
        uint8_t block[8];
        simeck64_encrypt_block_d64(key, ctr, block);
        size_t take = len - off;
        if (take > SIMECK64_BLOCK_BYTES_D64) take = SIMECK64_BLOCK_BYTES_D64;
        for (size_t j = 0U; j < take; ++j) out[off + j] = (uint8_t)(in[off + j] ^ block[j]);
        off += take;
    }
}
