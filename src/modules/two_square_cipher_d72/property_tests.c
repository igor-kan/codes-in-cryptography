#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(two_square_cipher_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* k1s[3] = {"", "KEY", "PLAYFAIR"};
    const char* k2s[3] = {"", "WORD", "EXAMPLE"};
    for (size_t t = 0U; t < 3U; ++t) {
        size_t k1l = 0U;
        size_t k2l = 0U;
        while (k1s[t][k1l] != (char)0) k1l += 1U;
        while (k2s[t][k2l] != (char)0) k2l += 1U;
        two_square_cipher_d72_t cipher;
        assert(two_square_cipher_d72_init(&cipher, k1s[t], k1l, k2s[t], k2l) == TWO_SQUARE_CIPHER_D72_OK);
        for (size_t len = 2U; len <= 64U; len += 6U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) {
                int v = (int)((t * 7U + i * 5U) % 25U);
                src[i] = (v < 9) ? (char)('A' + v) : (char)('A' + v + 1);
            }
            assert(two_square_cipher_d72_encrypt(&cipher, src, len, enc) == TWO_SQUARE_CIPHER_D72_OK);
            assert(two_square_cipher_d72_decrypt(&cipher, enc, len, dec) == TWO_SQUARE_CIPHER_D72_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
