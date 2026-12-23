#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(chaocipher_d73_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"", "KEY", "ZYXWVUT"};
    for (size_t t = 0U; t < 3U; ++t) {
        const char* lk = keys[t];
        const char* rk = keys[(t + 1U) % 3U];
        size_t llen = 0U;
        size_t rlen = 0U;
        while (lk[llen] != (char)0) llen += 1U;
        while (rk[rlen] != (char)0) rlen += 1U;
        chaocipher_d73_t cipher;
        assert(chaocipher_d73_init(&cipher, lk, llen, rk, rlen) == CHAOCIPHER_D73_OK);
        for (size_t len = 1U; len <= 64U; len += 7U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 5U + i * 7U) % 26U));
            assert(chaocipher_d73_encrypt(&cipher, src, len, enc) == CHAOCIPHER_D73_OK);
            assert(chaocipher_d73_decrypt(&cipher, enc, len, dec) == CHAOCIPHER_D73_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
