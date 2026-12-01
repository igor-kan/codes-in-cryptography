#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(gift64_block_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    gift64_key_d64_t key;
    uint8_t mk[8];
    for (size_t i = 0U; i < 8U; ++i) mk[i] = (uint8_t)(i * 7U + 5U);
    gift64_set_key_d64(&key, mk);
    for (unsigned t = 0U; t < 10U; ++t) {
        uint8_t blk[8];
        uint32_t s = 0x12345678U + t;
        for (size_t i = 0U; i < 8U; ++i) { s = s * 1664525U + 1013904223U; blk[i] = (uint8_t)(s >> 24); }
        uint8_t o[8];
        uint8_t e[8];
        uint8_t d[8];
        memcpy(o, blk, 8U);
        gift64_encrypt_block_d64(&key, blk, e);
        gift64_decrypt_block_d64(&key, e, d);
        assert(memcmp(o, d, 8U) == 0);
        o[0] ^= 0x40U;
        gift64_encrypt_block_d64(&key, o, d);
        assert(memcmp(e, d, 8U) != 0);
    }
    for (size_t len = 1U; len <= 17U; ++len) {
        uint8_t src[17];
        uint8_t enc[17];
        uint8_t dec[17];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 9U + 2U);
        gift64_ctr_crypt_d64(&key, 0xabcdeffedcba9876ULL, src, enc, len);
        gift64_ctr_crypt_d64(&key, 0xabcdeffedcba9876ULL, enc, dec, len);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
