#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(homophonic_substitution_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"", "KEYWORD", "ZYX"};
    for (size_t t = 0U; t < 3U; ++t) {
        homophonic_substitution_d72_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(homophonic_substitution_d72_init(&cipher, keys[t], kl) == HOMOPHONIC_SUBSTITUTION_D72_OK);
        for (size_t len = 1U; len <= 64U; len += 5U) {
            char src[72];
            char enc[160];
            char dec[72];
            size_t el = 0U;
            size_t dl = 0U;
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 7U + i * 5U) % 26U));
            assert(homophonic_substitution_d72_encrypt(&cipher, src, len, enc, &el) == HOMOPHONIC_SUBSTITUTION_D72_OK);
            assert(el == len * 2U);
            for (size_t i = 0U; i < el; ++i) assert(enc[i] >= '0' && enc[i] <= '9');
            assert(homophonic_substitution_d72_decrypt(&cipher, enc, el, dec, &dl) == HOMOPHONIC_SUBSTITUTION_D72_OK);
            assert(dl == len && memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
