#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(double_columnar_transposition_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[4] = {"A", "BA", "KEYWORD", "ZYXWVUT"};
    for (size_t t = 0U; t < 4U; ++t) {
        size_t k1l = 0U;
        size_t k2l = 0U;
        const char* k2 = keys[(t + 1U) % 4U];
        while (keys[t][k1l] != (char)0) k1l += 1U;
        while (k2[k2l] != (char)0) k2l += 1U;
        double_columnar_transposition_d72_t cipher;
        assert(double_columnar_transposition_d72_init(&cipher, keys[t], k1l, k2, k2l) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
        for (size_t len = 1U; len <= 64U; len += 7U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 5U + i * 7U) % 26U));
            assert(double_columnar_transposition_d72_encrypt(&cipher, src, len, enc) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
            assert(double_columnar_transposition_d72_decrypt(&cipher, enc, len, dec) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
