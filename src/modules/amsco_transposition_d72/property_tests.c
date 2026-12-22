#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(amsco_transposition_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[4] = {"A", "BA", "KEYWORD", "ZYXWVUT"};
    for (size_t t = 0U; t < 4U; ++t) {
        amsco_transposition_d72_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(amsco_transposition_d72_init(&cipher, keys[t], kl) == AMSCO_TRANSPOSITION_D72_OK);
        for (size_t len = 1U; len <= 64U; len += 5U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 7U + i * 5U) % 26U));
            assert(amsco_transposition_d72_encrypt(&cipher, src, len, enc) == AMSCO_TRANSPOSITION_D72_OK);
            assert(amsco_transposition_d72_decrypt(&cipher, enc, len, dec) == AMSCO_TRANSPOSITION_D72_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
