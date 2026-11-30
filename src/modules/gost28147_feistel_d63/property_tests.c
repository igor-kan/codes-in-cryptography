#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(gost28147_feistel_d63_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint8_t base_key[32];
    for (size_t i = 0U; i < 32U; ++i) base_key[i] = (uint8_t)((i * 11U + 3U) & 0xffU);
    gost28147_key_d63_t key;
    gost28147_set_key_d63(&key, base_key);
    for (unsigned t = 0U; t < 12U; ++t) {
        uint8_t block[8];
        uint32_t s = 0x12345678U + t;
        for (size_t i = 0U; i < 8U; ++i) {
            s = s * 1664525U + 1013904223U;
            block[i] = (uint8_t)(s >> 24);
        }
        uint8_t orig[8];
        uint8_t enc[8];
        uint8_t dec[8];
        memcpy(orig, block, 8U);
        gost28147_encrypt_block_d63(&key, block, enc);
        gost28147_decrypt_block_d63(&key, enc, dec);
        assert(memcmp(orig, dec, 8U) == 0);
        uint8_t other[8];
        memcpy(other, orig, 8U);
        other[7] ^= 0x80U;
        uint8_t enc2[8];
        gost28147_encrypt_block_d63(&key, other, enc2);
        assert(memcmp(enc, enc2, 8U) != 0);
    }
    for (size_t len = 1U; len <= 33U; ++len) {
        uint8_t src[33];
        uint8_t enc[33];
        uint8_t dec[33];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 9U + 2U);
        gost28147_ctr_crypt_d63(&key, 0xabcdeffedcba9876ULL, src, enc, len);
        gost28147_ctr_crypt_d63(&key, 0xabcdeffedcba9876ULL, enc, dec, len);
        assert(memcmp(src, dec, len) == 0);
        uint8_t again[33];
        gost28147_ctr_crypt_d63(&key, 0xabcdeffedcba9876ULL, src, again, len);
        assert(memcmp(enc, again, len) == 0);
        if (len > 0U) {
            uint8_t diff[33];
            gost28147_ctr_crypt_d63(&key, 0xabcdeffedcba9877ULL, src, diff, len);
            assert(memcmp(enc, diff, len) != 0);
        }
    }
    return 0;
}
