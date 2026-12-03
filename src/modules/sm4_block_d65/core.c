#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const uint8_t sm4_sbox_d65[256] = {
    0xd6U,0x90U,0xe9U,0xfeU,0xccU,0xe1U,0x3dU,0xb7U,0x16U,0xb6U,0x14U,0xc2U,0x28U,0xfbU,0x2cU,0x05U,
    0x2bU,0x67U,0x9aU,0x76U,0x2aU,0xbeU,0x04U,0xc3U,0xaaU,0x44U,0x13U,0x26U,0x49U,0x86U,0x06U,0x99U,
    0x9cU,0x42U,0x50U,0xf4U,0x91U,0xefU,0x98U,0x7aU,0x33U,0x54U,0x0bU,0x43U,0xedU,0xcfU,0xacU,0x62U,
    0xe4U,0xb3U,0x1cU,0xa9U,0xc9U,0x08U,0xe8U,0x95U,0x80U,0xdfU,0x94U,0xfaU,0x75U,0x8fU,0x3fU,0xa6U,
    0x47U,0x07U,0xa7U,0xfcU,0xf3U,0x73U,0x17U,0xbaU,0x83U,0x59U,0x3cU,0x19U,0xe6U,0x85U,0x4fU,0xa8U,
    0x68U,0x6bU,0x81U,0xb2U,0x71U,0x64U,0xdaU,0x8bU,0xf8U,0xebU,0x0fU,0x4bU,0x70U,0x56U,0x9dU,0x35U,
    0x1eU,0x24U,0x0eU,0x5eU,0x63U,0x58U,0xd1U,0xa2U,0x25U,0x22U,0x7cU,0x3bU,0x01U,0x21U,0x78U,0x87U,
    0xd4U,0x00U,0x46U,0x57U,0x9fU,0xd3U,0x27U,0x52U,0x4cU,0x36U,0x02U,0xe7U,0xa0U,0xc4U,0xc8U,0x9eU,
    0xeaU,0xbfU,0x8aU,0xd2U,0x40U,0xc7U,0x38U,0xb5U,0xa3U,0xf7U,0xf2U,0xceU,0xf9U,0x61U,0x15U,0xa1U,
    0xe0U,0xaeU,0x5dU,0xa4U,0x9bU,0x34U,0x1aU,0x55U,0xadU,0x93U,0x32U,0x30U,0xf5U,0x8cU,0xb1U,0xe3U,
    0x1dU,0xf6U,0xe2U,0x2eU,0x82U,0x66U,0xcaU,0x60U,0xc0U,0x29U,0x23U,0xabU,0x0dU,0x53U,0x4eU,0x6fU,
    0xd5U,0xdbU,0x37U,0x45U,0xdeU,0xfdU,0x8eU,0x2fU,0x03U,0xffU,0x6aU,0x72U,0x6dU,0x6cU,0x5bU,0x51U,
    0x8dU,0x1bU,0xafU,0x92U,0xbbU,0xddU,0xbcU,0x7fU,0x11U,0xd9U,0x5cU,0x41U,0x1fU,0x10U,0x5aU,0xd8U,
    0x0aU,0xc1U,0x31U,0x88U,0xa5U,0xcdU,0x7bU,0xbdU,0x2dU,0x74U,0xd0U,0x12U,0xb8U,0xe5U,0xb4U,0xb0U,
    0x89U,0x69U,0x97U,0x4aU,0x0cU,0x96U,0x77U,0x7eU,0x65U,0xb9U,0xf1U,0x09U,0xc5U,0x6eU,0xc6U,0x84U,
    0x18U,0xf0U,0x7dU,0xecU,0x3aU,0xdcU,0x4dU,0x20U,0x79U,0xeeU,0x5fU,0x3eU,0xd7U,0xcbU,0x39U,0x48U
};

static const uint32_t sm4_fk_d65[4] = {0xa3b1bac6U, 0x56aa3350U, 0x677d9197U, 0xb27022dcU};

static uint32_t sm4_rol_d65(uint32_t x, unsigned n) {
    return (x << n) | (x >> (32U - n));
}

static uint32_t sm4_tau_d65(uint32_t x) {
    return ((uint32_t)sm4_sbox_d65[(x >> 24) & 0xffU] << 24) |
           ((uint32_t)sm4_sbox_d65[(x >> 16) & 0xffU] << 16) |
           ((uint32_t)sm4_sbox_d65[(x >> 8) & 0xffU] << 8) |
           ((uint32_t)sm4_sbox_d65[x & 0xffU]);
}

static uint32_t sm4_l_d65(uint32_t x) {
    return x ^ sm4_rol_d65(x, 2U) ^ sm4_rol_d65(x, 10U) ^ sm4_rol_d65(x, 18U) ^ sm4_rol_d65(x, 24U);
}

static uint32_t sm4_lp_d65(uint32_t x) {
    return x ^ sm4_rol_d65(x, 13U) ^ sm4_rol_d65(x, 23U);
}

static uint32_t sm4_t_d65(uint32_t x) {
    return sm4_l_d65(sm4_tau_d65(x));
}

static uint32_t sm4_tp_d65(uint32_t x) {
    return sm4_lp_d65(sm4_tau_d65(x));
}

static uint32_t sm4_load_be32_d65(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void sm4_store_be32_d65(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffU);
    p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU);
    p[3] = (uint8_t)(v & 0xffU);
}

static uint32_t sm4_ck_d65(unsigned i) {
    uint32_t w = 0U;
    for (unsigned j = 0U; j < 4U; ++j) {
        uint8_t c = (uint8_t)(((4U * i) + j) * 7U);
        w = (w << 8) | (uint32_t)c;
    }
    return w;
}

void sm4_set_key_d65(sm4_key_d65_t* key, const uint8_t master[SM4_KEY_BYTES_D65]) {
    if (key == NULL || master == NULL) return;
    uint32_t k[SM4_ROUNDS_D65 + 4U];
    for (unsigned i = 0U; i < 4U; ++i) {
        k[i] = sm4_load_be32_d65(master + 4U * i) ^ sm4_fk_d65[i];
    }
    for (unsigned i = 0U; i < SM4_ROUNDS_D65; ++i) {
        uint32_t mix = k[i + 1U] ^ k[i + 2U] ^ k[i + 3U] ^ sm4_ck_d65(i);
        k[i + 4U] = k[i] ^ sm4_tp_d65(mix);
        key->rk[i] = k[i + 4U];
    }
}

void sm4_encrypt_block_d65(const sm4_key_d65_t* key, const uint8_t in[SM4_BLOCK_BYTES_D65], uint8_t out[SM4_BLOCK_BYTES_D65]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint32_t x[SM4_ROUNDS_D65 + 4U];
    for (unsigned i = 0U; i < 4U; ++i) x[i] = sm4_load_be32_d65(in + 4U * i);
    for (unsigned i = 0U; i < SM4_ROUNDS_D65; ++i) {
        uint32_t mix = x[i + 1U] ^ x[i + 2U] ^ x[i + 3U] ^ key->rk[i];
        x[i + 4U] = x[i] ^ sm4_t_d65(mix);
    }
    for (unsigned i = 0U; i < 4U; ++i) {
        sm4_store_be32_d65(out + 4U * i, x[SM4_ROUNDS_D65 + 3U - i]);
    }
}

void sm4_decrypt_block_d65(const sm4_key_d65_t* key, const uint8_t in[SM4_BLOCK_BYTES_D65], uint8_t out[SM4_BLOCK_BYTES_D65]) {
    if (key == NULL || in == NULL || out == NULL) return;
    uint32_t x[SM4_ROUNDS_D65 + 4U];
    for (unsigned i = 0U; i < 4U; ++i) {
        x[SM4_ROUNDS_D65 + i] = sm4_load_be32_d65(in + 4U * (3U - i));
    }
    for (int i = (int)SM4_ROUNDS_D65 - 1; i >= 0; --i) {
        uint32_t mix = x[(unsigned)i + 1U] ^ x[(unsigned)i + 2U] ^ x[(unsigned)i + 3U] ^ key->rk[(unsigned)i];
        x[(unsigned)i] = x[(unsigned)i + 4U] ^ sm4_t_d65(mix);
    }
    for (unsigned i = 0U; i < 4U; ++i) sm4_store_be32_d65(out + 4U * i, x[i]);
}

void sm4_ctr_crypt_d65(const sm4_key_d65_t* key, const uint8_t nonce[8], const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || nonce == NULL || in == NULL || out == NULL) return;
    size_t off = 0U;
    uint64_t block_index = 0U;
    while (off < len) {
        uint8_t ctr[SM4_BLOCK_BYTES_D65];
        memcpy(ctr, nonce, 8U);
        for (unsigned i = 0U; i < 8U; ++i) {
            ctr[8U + i] = (uint8_t)((block_index >> (8U * (7U - i))) & 0xffU);
        }
        uint8_t stream[SM4_BLOCK_BYTES_D65];
        sm4_encrypt_block_d65(key, ctr, stream);
        size_t take = len - off;
        if (take > SM4_BLOCK_BYTES_D65) take = SM4_BLOCK_BYTES_D65;
        for (size_t i = 0U; i < take; ++i) out[off + i] = (uint8_t)(in[off + i] ^ stream[i]);
        off += take;
        block_index += 1U;
    }
}
