#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(idea_block_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    idea_block_d66_key_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 17U + 3U);
    idea_block_d66_set_key(&key, mk);
    for (unsigned t = 0U; t < 12U; ++t) {
        uint8_t blk[8];
        uint8_t enc[8];
        uint8_t dec[8];
        uint32_t s = 0x12345678U + t;
        for (size_t i = 0U; i < 8U; ++i) { s = s * 1664525U + 1013904223U; blk[i] = (uint8_t)(s >> 24); }
        idea_block_d66_encrypt_block(&key, blk, enc);
        idea_block_d66_decrypt_block(&key, enc, dec);
        assert(memcmp(blk, dec, 8U) == 0);
        enc[t & 7U] ^= 0x01U;
        assert(memcmp(blk, enc, 8U) != 0);
    }
    return 0;
}
