#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(simeck64_block_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    simeck64_key_d64_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 5U + 1U);
    simeck64_set_key_d64(&key, mk);
    for (unsigned t = 0U; t < 12U; ++t) {
        uint8_t blk[8];
        uint32_t s = 0x9e3779b9U + t;
        for (size_t i = 0U; i < 8U; ++i) { s = s * 1103515245U + 12345U; blk[i] = (uint8_t)(s >> 16); }
        uint8_t o[8];
        uint8_t e[8];
        uint8_t d[8];
        memcpy(o, blk, 8U);
        simeck64_encrypt_block_d64(&key, blk, e);
        simeck64_decrypt_block_d64(&key, e, d);
        assert(memcmp(o, d, 8U) == 0);
        o[7] ^= 0x01U;
        simeck64_encrypt_block_d64(&key, o, d);
        assert(memcmp(e, d, 8U) != 0);
    }
    for (size_t len = 1U; len <= 20U; ++len) {
        uint8_t src[20];
        uint8_t enc[20];
        uint8_t dec[20];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 7U + 3U);
        simeck64_ctr_crypt_d64(&key, 0xfeedfacecafebeefULL, src, enc, len);
        simeck64_ctr_crypt_d64(&key, 0xfeedfacecafebeefULL, enc, dec, len);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
