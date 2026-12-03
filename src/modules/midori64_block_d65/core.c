#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint8_t midori_sbox_d65[16] = {
    0xcU,0xaU,0xdU,0x3U,0xeU,0xbU,0xfU,0x7U,
    0x8U,0x9U,0x1U,0x5U,0x0U,0x2U,0x4U,0x6U
};

static const uint8_t midori_shuffle_d65[16] = {
    0U,10U,5U,15U,14U,4U,11U,1U,
    9U,3U,12U,6U,7U,13U,2U,8U
};

static uint8_t midori_sbox_inv_d65(uint8_t v) {
    for (unsigned i = 0U; i < 16U; ++i) {
        if (midori_sbox_d65[i] == v) return (uint8_t)i;
    }
    return 0U;
}

static void midori_split_bytes_d65(const uint8_t bytes[8], uint8_t nibbles[16]) {
    for (unsigned i = 0U; i < 8U; ++i) {
        nibbles[2U * i] = (uint8_t)(bytes[i] >> 4);
        nibbles[2U * i + 1U] = (uint8_t)(bytes[i] & 0x0fU);
    }
}

static void midori_join_bytes_d65(const uint8_t nibbles[16], uint8_t bytes[8]) {
    for (unsigned i = 0U; i < 8U; ++i) {
        bytes[i] = (uint8_t)((nibbles[2U * i] << 4) | nibbles[2U * i + 1U]);
    }
}

static void midori_sub_d65(uint8_t st[16], bool inverse) {
    for (unsigned i = 0U; i < 16U; ++i) {
        st[i] = inverse ? midori_sbox_inv_d65(st[i]) : midori_sbox_d65[st[i]];
    }
}

static void midori_shuffle_state_d65(uint8_t st[16], bool inverse) {
    uint8_t tmp[16];
    memcpy(tmp, st, 16U);
    for (unsigned i = 0U; i < 16U; ++i) {
        if (!inverse) {
            st[i] = tmp[midori_shuffle_d65[i]];
        } else {
            st[midori_shuffle_d65[i]] = tmp[i];
        }
    }
}

static void midori_mix_d65(uint8_t st[16]) {
    for (unsigned col = 0U; col < 4U; ++col) {
        uint8_t a = st[col];
        uint8_t b = st[col + 4U];
        uint8_t c = st[col + 8U];
        uint8_t d = st[col + 12U];
        st[col] = (uint8_t)(b ^ c ^ d);
        st[col + 4U] = (uint8_t)(a ^ c ^ d);
        st[col + 8U] = (uint8_t)(a ^ b ^ d);
        st[col + 12U] = (uint8_t)(a ^ b ^ c);
    }
}

void midori64_set_key_d65(midori64_key_d65_t* key, const uint8_t master[MIDORI_KEY_BYTES_D65]) {
    if (key == NULL || master == NULL) return;
    uint8_t k0[16];
    midori_split_bytes_d65(master, k0);
    midori_split_bytes_d65(master + 8, key->k1);
    for (unsigned i = 0U; i < 16U; ++i) {
        key->w0[i] = (uint8_t)(k0[i] ^ key->k1[i]);
        key->w1[i] = (uint8_t)(k0[i] ^ key->k1[(i + 1U) % 16U]);
        key->w2[i] = (uint8_t)(k0[i] ^ key->k1[(i + 15U) % 16U]);
        key->w3[i] = (uint8_t)(k0[i] ^ key->k1[(i + 2U) % 16U]);
        key->w4[i] = (uint8_t)(k0[i] ^ key->k1[(i + 14U) % 16U]);
    }
}

void midori64_encrypt_block_d65(const midori64_key_d65_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint8_t st[16];
    midori_split_bytes_d65(in, st);
    for (unsigned i = 0U; i < 16U; ++i) st[i] ^= key->w0[i];
    for (unsigned round = 0U; round < MIDORI_ROUNDS_D65; ++round) {
        midori_sub_d65(st, false);
        midori_shuffle_state_d65(st, false);
        midori_mix_d65(st);
        for (unsigned i = 0U; i < 16U; ++i) st[i] ^= key->k1[i];
    }
    for (unsigned i = 0U; i < 16U; ++i) {
        st[i] ^= key->w1[i];
        st[i] ^= key->w2[i];
        st[i] ^= key->w3[i];
        st[i] ^= key->w4[i];
    }
    midori_join_bytes_d65(st, out);
}

void midori64_decrypt_block_d65(const midori64_key_d65_t* key, const uint8_t in[8], uint8_t out[8]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint8_t st[16];
    midori_split_bytes_d65(in, st);
    for (unsigned i = 0U; i < 16U; ++i) {
        st[i] ^= key->w4[i];
        st[i] ^= key->w3[i];
        st[i] ^= key->w2[i];
        st[i] ^= key->w1[i];
    }
    for (int round = (int)MIDORI_ROUNDS_D65 - 1; round >= 0; --round) {
        for (unsigned i = 0U; i < 16U; ++i) st[i] ^= key->k1[i];
        midori_mix_d65(st);
        midori_shuffle_state_d65(st, true);
        midori_sub_d65(st, true);
    }
    for (unsigned i = 0U; i < 16U; ++i) st[i] ^= key->w0[i];
    midori_join_bytes_d65(st, out);
}
