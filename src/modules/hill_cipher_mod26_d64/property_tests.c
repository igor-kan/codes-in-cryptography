#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(hill_cipher_mod26_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    hill_key_d64_t key;
    int32_t mat[9] = {1, 2, 3, 0, 1, 4, 5, 6, 0};
    assert(hill_set_key_d64(&key, mat) == HILL_CIPHER_MOD26_D64_OK);
    for (unsigned t = 0U; t < 8U; ++t) {
        uint8_t src[9];
        uint8_t enc[9];
        uint8_t dec[9];
        uint32_t s = 0xbeef0000U + t;
        for (size_t i = 0U; i < 9U; ++i) { s = s * 1664525U + 1013904223U; src[i] = (uint8_t)('A' + (s % 26U)); }
        hill_encrypt_block_d64(&key, src, enc, 9U);
        hill_decrypt_block_d64(&key, enc, dec, 9U);
        assert(memcmp(src, dec, 9U) == 0);
    }
    int32_t swap[9] = {0, 1, 0, 1, 0, 0, 0, 0, 1};
    hill_key_d64_t alt;
    assert(hill_set_key_d64(&alt, swap) == HILL_CIPHER_MOD26_D64_OK);
    uint8_t msg[6] = {'H','I','D','E','M','E'};
    uint8_t out1[6];
    uint8_t out2[6];
    hill_encrypt_block_d64(&key, msg, out1, 6U);
    hill_encrypt_block_d64(&alt, msg, out2, 6U);
    assert(memcmp(out1, out2, 6U) != 0);
    return 0;
}
