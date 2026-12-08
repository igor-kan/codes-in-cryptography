#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

#define IDEA_MOD_D66 65537U

static uint16_t idea_mul_d66(uint16_t a, uint16_t b) {
    uint32_t aa = (a == 0U) ? 65536U : (uint32_t)a;
    uint32_t bb = (b == 0U) ? 65536U : (uint32_t)b;
    uint32_t r = (uint32_t)(((uint64_t)aa * (uint64_t)bb) % IDEA_MOD_D66);
    return (uint16_t)((r == 65536U) ? 0U : r);
}

static uint16_t idea_add_d66(uint16_t a, uint16_t b) {
    return (uint16_t)(((uint32_t)a + (uint32_t)b) & 0xffffU);
}

static uint16_t idea_sub_d66(uint16_t a, uint16_t b) {
    return (uint16_t)(((uint32_t)a - (uint32_t)b) & 0xffffU);
}

static uint16_t idea_inv_d66(uint16_t a) {
    int64_t t = 0;
    int64_t newt = 1;
    int64_t r = 65537;
    int64_t newr = (a == 0U) ? 65536 : (int64_t)a;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt;
        t = newt;
        newt = tmp;
        tmp = r - q * newr;
        r = newr;
        newr = tmp;
    }
    if (r != 1) return 0U;
    t %= 65537;
    if (t < 0) t += 65537;
    return (uint16_t)((t == 65536) ? 0 : t);
}

void idea_block_d66_set_key(idea_block_d66_key_t* key, const uint8_t master[IDEA_KEY_BYTES_D66]) {
    if (key == NULL || master == NULL) return;
    uint32_t w[4];
    for (unsigned i = 0U; i < 4U; ++i) {
        w[i] = ((uint32_t)master[4U * i] << 24) | ((uint32_t)master[4U * i + 1U] << 16) |
               ((uint32_t)master[4U * i + 2U] << 8) | (uint32_t)master[4U * i + 3U];
    }
    for (unsigned i = 0U; i < IDEA_SUBKEYS_D66; ++i) {
        if (i > 0U && (i % 8U) == 0U) {
            uint32_t n0 = (w[0] << 25) | (w[1] >> 7);
            uint32_t n1 = (w[1] << 25) | (w[2] >> 7);
            uint32_t n2 = (w[2] << 25) | (w[3] >> 7);
            uint32_t n3 = (w[3] << 25) | (w[0] >> 7);
            w[0] = n0; w[1] = n1; w[2] = n2; w[3] = n3;
        }
        unsigned j = i % 8U;
        uint32_t word = w[j / 2U];
        key->ek[i] = (uint16_t)(((j % 2U) == 0U) ? ((word >> 16) & 0xffffU) : (word & 0xffffU));
    }
}

void idea_block_d66_encrypt_block(const idea_block_d66_key_t* key, const uint8_t in[IDEA_BLOCK_BYTES_D66], uint8_t out[IDEA_BLOCK_BYTES_D66]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint16_t x[4];
    for (unsigned i = 0U; i < 4U; ++i) {
        x[i] = (uint16_t)(((uint16_t)in[2U * i] << 8) | (uint16_t)in[2U * i + 1U]);
    }
    for (unsigned r = 0U; r < IDEA_ROUNDS_D66; ++r) {
        const uint16_t* k = &key->ek[6U * r];
        uint16_t a = idea_mul_d66(x[0], k[0]);
        uint16_t b = idea_add_d66(x[1], k[1]);
        uint16_t c = idea_add_d66(x[2], k[2]);
        uint16_t d = idea_mul_d66(x[3], k[3]);
        uint16_t t0 = idea_mul_d66((uint16_t)(a ^ c), k[4]);
        uint16_t t1 = idea_mul_d66(idea_add_d66(t0, (uint16_t)(b ^ d)), k[5]);
        uint16_t t2 = idea_add_d66(t0, t1);
        x[0] = (uint16_t)(a ^ t1);
        x[1] = (uint16_t)(c ^ t1);
        x[2] = (uint16_t)(b ^ t2);
        x[3] = (uint16_t)(d ^ t2);
    }
    uint16_t y[4];
    y[0] = idea_mul_d66(x[0], key->ek[48]);
    y[1] = idea_add_d66(x[2], key->ek[49]);
    y[2] = idea_add_d66(x[1], key->ek[50]);
    y[3] = idea_mul_d66(x[3], key->ek[51]);
    for (unsigned i = 0U; i < 4U; ++i) {
        out[2U * i] = (uint8_t)((y[i] >> 8) & 0xffU);
        out[2U * i + 1U] = (uint8_t)(y[i] & 0xffU);
    }
}

void idea_block_d66_decrypt_block(const idea_block_d66_key_t* key, const uint8_t in[IDEA_BLOCK_BYTES_D66], uint8_t out[IDEA_BLOCK_BYTES_D66]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint16_t y[4];
    for (unsigned i = 0U; i < 4U; ++i) {
        y[i] = (uint16_t)(((uint16_t)in[2U * i] << 8) | (uint16_t)in[2U * i + 1U]);
    }
    uint16_t x[4];
    x[0] = idea_mul_d66(y[0], idea_inv_d66(key->ek[48]));
    x[1] = idea_sub_d66(y[2], key->ek[50]);
    x[2] = idea_sub_d66(y[1], key->ek[49]);
    x[3] = idea_mul_d66(y[3], idea_inv_d66(key->ek[51]));
    for (int r = (int)IDEA_ROUNDS_D66 - 1; r >= 0; --r) {
        const uint16_t* k = &key->ek[6U * (unsigned)r];
        uint16_t t0 = idea_mul_d66((uint16_t)(x[0] ^ x[1]), k[4]);
        uint16_t t1 = idea_mul_d66(idea_add_d66(t0, (uint16_t)(x[2] ^ x[3])), k[5]);
        uint16_t t2 = idea_add_d66(t0, t1);
        uint16_t a = (uint16_t)(x[0] ^ t1);
        uint16_t c = (uint16_t)(x[1] ^ t1);
        uint16_t b = (uint16_t)(x[2] ^ t2);
        uint16_t d = (uint16_t)(x[3] ^ t2);
        x[0] = idea_mul_d66(a, idea_inv_d66(k[0]));
        x[1] = idea_sub_d66(b, k[1]);
        x[2] = idea_sub_d66(c, k[2]);
        x[3] = idea_mul_d66(d, idea_inv_d66(k[3]));
    }
    for (unsigned i = 0U; i < 4U; ++i) {
        out[2U * i] = (uint8_t)((x[i] >> 8) & 0xffU);
        out[2U * i + 1U] = (uint8_t)(x[i] & 0xffU);
    }
}
