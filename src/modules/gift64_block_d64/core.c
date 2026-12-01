#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint8_t gift64_sbox_d64[16] = {1U, 10U, 4U, 12U, 6U, 15U, 3U, 9U, 2U, 13U, 11U, 7U, 5U, 0U, 8U, 14U};

static uint8_t gift64_sbox_inv_d64(uint8_t v) {
    for (unsigned x = 0U; x < 16U; ++x) {
        if (gift64_sbox_d64[x] == v) return (uint8_t)x;
    }
    return 0U;
}

static uint64_t gift64_load_le64_d64(const uint8_t* p) {
    uint64_t v = 0U;
    for (unsigned i = 0U; i < 8U; ++i) v |= (uint64_t)p[i] << (8U * i);
    return v;
}

static void gift64_store_le64_d64(uint8_t* p, uint64_t v) {
    for (unsigned i = 0U; i < 8U; ++i) p[i] = (uint8_t)((v >> (8U * i)) & 0xffU);
}

static uint64_t gift64_sub_layer_d64(uint64_t s, bool inverse) {
    uint64_t out = 0U;
    for (unsigned i = 0U; i < 16U; ++i) {
        uint8_t nib = (uint8_t)((s >> (4U * i)) & 0xfU);
        uint8_t sub = inverse ? gift64_sbox_inv_d64(nib) : gift64_sbox_d64[nib];
        out |= (uint64_t)sub << (4U * i);
    }
    return out;
}

static uint64_t gift64_perm_bits_d64(uint64_t s, bool inverse) {
    uint64_t out = 0U;
    for (unsigned i = 0U; i < 64U; ++i) {
        unsigned src = i;
        unsigned dst = (i * 17U + 3U) & 63U;
        if (inverse) {
            src = i;
            dst = (((i + 61U) & 63U) * 49U) & 63U;
        }
        if (((s >> src) & 1U) != 0U) out |= 1ULL << dst;
    }
    return out;
}

static uint64_t gift64_round_const_d64(unsigned r) {
    return ((uint64_t)(r + 1U) * 0x0123456789abcdefULL) ^ (0x9e3779b97f4a7c15ULL >> (r & 63U));
}

void gift64_set_key_d64(gift64_key_d64_t* key, const uint8_t master[8]) {
    if (key == NULL || master == NULL) return;
    uint64_t base = gift64_load_le64_d64(master);
    for (unsigned r = 0U; r < GIFT64_ROUNDS_D64; ++r) {
        unsigned sh = r & 63U;
        uint64_t rot = (base << sh) | (base >> ((64U - sh) & 63U));
        key->rk[r] = rot ^ (0x9e3779b97f4a7c15ULL * (uint64_t)(r + 1U));
    }
}

void gift64_encrypt_block_d64(const gift64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint64_t s = gift64_load_le64_d64(in);
    for (unsigned r = 0U; r < GIFT64_ROUNDS_D64; ++r) {
        s = gift64_sub_layer_d64(s, false);
        s = gift64_perm_bits_d64(s, false);
        s ^= key->rk[r];
        s ^= gift64_round_const_d64(r);
    }
    gift64_store_le64_d64(out, s);
}

void gift64_decrypt_block_d64(const gift64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint64_t s = gift64_load_le64_d64(in);
    for (int r = (int)GIFT64_ROUNDS_D64 - 1; r >= 0; --r) {
        s ^= gift64_round_const_d64((unsigned)r);
        s ^= key->rk[r];
        s = gift64_perm_bits_d64(s, true);
        s = gift64_sub_layer_d64(s, true);
    }
    gift64_store_le64_d64(out, s);
}

void gift64_ctr_crypt_d64(const gift64_key_d64_t* key, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || in == NULL || out == NULL) return;
    size_t off = 0U;
    while (off < len) {
        uint64_t counter = nonce + (uint64_t)(off / GIFT64_BLOCK_BYTES_D64);
        uint8_t ctr[8];
        gift64_store_le64_d64(ctr, counter);
        uint8_t block[8];
        gift64_encrypt_block_d64(key, ctr, block);
        size_t take = len - off;
        if (take > GIFT64_BLOCK_BYTES_D64) take = GIFT64_BLOCK_BYTES_D64;
        for (size_t j = 0U; j < take; ++j) out[off + j] = (uint8_t)(in[off + j] ^ block[j]);
        off += take;
    }
}
