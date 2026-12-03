#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(sm4_block_d65_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    sm4_key_d65_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 17U + 3U);
    sm4_set_key_d65(&key, mk);
    for (unsigned t = 0U; t < 10U; ++t) {
        uint8_t blk[16];
        uint8_t enc[16];
        uint8_t dec[16];
        uint32_t s = 0x12345678U + t;
        for (size_t i = 0U; i < 16U; ++i) { s = s * 1664525U + 1013904223U; blk[i] = (uint8_t)(s >> 24); }
        sm4_encrypt_block_d65(&key, blk, enc);
        sm4_decrypt_block_d65(&key, enc, dec);
        assert(memcmp(blk, dec, 16U) == 0);
        enc[0] ^= 0x80U;
        assert(memcmp(blk, enc, 16U) != 0);
    }
    uint8_t nonce[8] = {9U,8U,7U,6U,5U,4U,3U,2U};
    for (size_t len = 1U; len <= 20U; ++len) {
        uint8_t src[20];
        uint8_t enc[20];
        uint8_t dec[20];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 11U + 7U);
        sm4_ctr_crypt_d65(&key, nonce, src, enc, len);
        sm4_ctr_crypt_d65(&key, nonce, enc, dec, len);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
