#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(rectangle_block_d65_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    rectangle_key_d65_t key;
    uint8_t mk[10];
    for (size_t i = 0U; i < 10U; ++i) mk[i] = (uint8_t)(i * 23U + 5U);
    rectangle_set_key_d65(&key, mk);
    for (unsigned t = 0U; t < 12U; ++t) {
        uint8_t blk[8];
        uint8_t enc[8];
        uint8_t dec[8];
        uint32_t s = 0x9e3779b9U + t;
        for (size_t i = 0U; i < 8U; ++i) { s = s * 1103515245U + 12345U; blk[i] = (uint8_t)(s >> 16); }
        rectangle_encrypt_block_d65(&key, blk, enc);
        rectangle_decrypt_block_d65(&key, enc, dec);
        assert(memcmp(blk, dec, 8U) == 0);
        enc[t & 7U] ^= 0x01U;
        assert(memcmp(blk, enc, 8U) != 0);
    }
    return 0;
}
