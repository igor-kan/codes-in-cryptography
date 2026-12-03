#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint8_t rectangle_sbox_d65[16] = {
    0x9U,0x4U,0xfU,0xaU,0xeU,0x1U,0xdU,0x2U,
    0x0U,0x5U,0x7U,0x3U,0x8U,0x6U,0xcU,0xbU
};

static uint8_t rectangle_sbox_inv_d65(uint8_t v) {
    for (unsigned i = 0U; i < 16U; ++i) {
        if (rectangle_sbox_d65[i] == v) return (uint8_t)i;
    }
    return 0U;
}

static uint16_t rectangle_sub_d65(uint16_t word, bool inverse) {
    uint16_t out = 0U;
    for (unsigned i = 0U; i < 4U; ++i) {
        uint8_t nib = (uint8_t)((word >> (4U * i)) & 0xfU);
        uint8_t sub = inverse ? rectangle_sbox_inv_d65(nib) : rectangle_sbox_d65[nib];
        out |= (uint16_t)((uint16_t)sub << (4U * i));
    }
    return out;
}

static uint16_t rectangle_rot_left_d65(uint16_t word, unsigned nibbles) {
    unsigned bits = 4U * nibbles;
    if (bits == 0U) return word;
    return (uint16_t)(((word << bits) | (word >> (16U - bits))) & 0xffffU);
}

static uint16_t rectangle_rot_right_d65(uint16_t word, unsigned nibbles) {
    unsigned bits = 4U * nibbles;
    if (bits == 0U) return word;
    return (uint16_t)(((word >> bits) | (word << (16U - bits))) & 0xffffU);
}

void rectangle_set_key_d65(rectangle_key_d65_t* key, const uint8_t master[RECTANGLE_KEY_BYTES_D65]) {
    if (key == NULL || master == NULL) return;
    uint16_t k[5];
    for (unsigned i = 0U; i < 5U; ++i) {
        k[i] = (uint16_t)(((uint16_t)master[2U * i] << 8) | (uint16_t)master[2U * i + 1U]);
    }
    for (unsigned r = 0U; r < RECTANGLE_ROUNDS_D65; ++r) {
        key->rk[r] = k[0];
        uint16_t mixed = rectangle_sub_d65(k[0], false);
        uint16_t rc = (uint16_t)(((uint16_t)((r + 1U) & 0x1fU)) << 11);
        k[0] = k[1];
        k[1] = k[2];
        k[2] = k[3];
        k[3] = k[4];
        k[4] = (uint16_t)(mixed ^ rc);
    }
}

void rectangle_encrypt_block_d65(const rectangle_key_d65_t* key, const uint8_t in[RECTANGLE_BLOCK_BYTES_D65], uint8_t out[RECTANGLE_BLOCK_BYTES_D65]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint16_t st[4];
    for (unsigned r = 0U; r < 4U; ++r) {
        st[r] = (uint16_t)(((uint16_t)in[2U * r] << 8) | (uint16_t)in[2U * r + 1U]);
    }
    for (unsigned round = 0U; round < RECTANGLE_ROUNDS_D65; ++round) {
        for (unsigned r = 0U; r < 4U; ++r) st[r] ^= key->rk[round];
        for (unsigned r = 0U; r < 4U; ++r) st[r] = rectangle_sub_d65(st[r], false);
        for (unsigned r = 0U; r < 4U; ++r) st[r] = rectangle_rot_left_d65(st[r], r);
    }
    for (unsigned r = 0U; r < 4U; ++r) {
        out[2U * r] = (uint8_t)((st[r] >> 8) & 0xffU);
        out[2U * r + 1U] = (uint8_t)(st[r] & 0xffU);
    }
}

void rectangle_decrypt_block_d65(const rectangle_key_d65_t* key, const uint8_t in[RECTANGLE_BLOCK_BYTES_D65], uint8_t out[RECTANGLE_BLOCK_BYTES_D65]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint16_t st[4];
    for (unsigned r = 0U; r < 4U; ++r) {
        st[r] = (uint16_t)(((uint16_t)in[2U * r] << 8) | (uint16_t)in[2U * r + 1U]);
    }
    for (int round = (int)RECTANGLE_ROUNDS_D65 - 1; round >= 0; --round) {
        for (unsigned r = 0U; r < 4U; ++r) st[r] = rectangle_rot_right_d65(st[r], r);
        for (unsigned r = 0U; r < 4U; ++r) st[r] = rectangle_sub_d65(st[r], true);
        for (unsigned r = 0U; r < 4U; ++r) st[r] ^= key->rk[(unsigned)round];
    }
    for (unsigned r = 0U; r < 4U; ++r) {
        out[2U * r] = (uint8_t)((st[r] >> 8) & 0xffU);
        out[2U * r + 1U] = (uint8_t)(st[r] & 0xffU);
    }
}
