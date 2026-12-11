#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(columnar_transposition_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (size_t kl = 1U; kl <= 8U; ++kl) {
        char keyword[8];
        for (size_t i = 0U; i < kl; ++i) keyword[i] = (char)('A' + (char)((kl * 3U + i * 5U) % 26U));
        columnar_transposition_d69_t cipher;
        assert(columnar_transposition_d69_init(&cipher, keyword, kl) == COLUMNAR_TRANSPOSITION_D69_OK);
        for (size_t len = 1U; len <= 40U; len += 5U) {
            char src[48];
            char enc[48];
            char dec[48];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((i * 7U + kl) % 26U));
            assert(columnar_transposition_d69_encrypt(&cipher, src, len, enc) == COLUMNAR_TRANSPOSITION_D69_OK);
            assert(columnar_transposition_d69_decrypt(&cipher, enc, len, dec) == COLUMNAR_TRANSPOSITION_D69_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
