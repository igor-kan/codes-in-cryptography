#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(scytale_transposition_d70_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (size_t cols = 1U; cols <= 8U; ++cols) {
        scytale_transposition_d70_t cipher;
        assert(scytale_transposition_d70_init(&cipher, cols) == SCYTALE_TRANSPOSITION_D70_OK);
        for (size_t len = 1U; len <= 48U; len += 5U) {
            char src[56];
            char enc[56];
            char dec[56];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((cols * 7U + i * 3U) % 26U));
            assert(scytale_transposition_d70_encrypt(&cipher, src, len, enc) == SCYTALE_TRANSPOSITION_D70_OK);
            assert(scytale_transposition_d70_decrypt(&cipher, enc, len, dec) == SCYTALE_TRANSPOSITION_D70_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
