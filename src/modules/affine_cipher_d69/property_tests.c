#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(affine_cipher_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const int aval[12] = {1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23, 25};
    for (size_t t = 0U; t < 20U; ++t) {
        affine_cipher_d69_key_t key;
        assert(affine_cipher_d69_init(&key, aval[t % 12U], (int)(t % 26U)) == AFFINE_CIPHER_D69_OK);
        char src[33];
        char enc[33];
        char dec[33];
        size_t len = (t % 16U) + 1U;
        for (size_t i = 0U; i < len; ++i) {
            src[i] = (char)('A' + (char)((t * 7U + i * 3U) % 26U));
        }
        assert(affine_cipher_d69_encrypt(&key, src, len, enc) == AFFINE_CIPHER_D69_OK);
        assert(affine_cipher_d69_decrypt(&key, enc, len, dec) == AFFINE_CIPHER_D69_OK);
        assert(memcmp(src, dec, len) == 0);
        for (size_t i = 0U; i < len; ++i) {
            assert(enc[i] >= 'A' && enc[i] <= 'Z');
        }
    }
    return 0;
}
