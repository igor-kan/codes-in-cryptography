#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(balloon_kdf_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (unsigned t = 0U; t < 6U; ++t) {
        uint8_t pw[10];
        uint8_t salt[10];
        for (size_t i = 0U; i < 10U; ++i) {
            pw[i] = (uint8_t)(t * 7U + i * 3U + 1U);
            salt[i] = (uint8_t)(t * 11U + i * 5U + 2U);
        }
        uint8_t a[32];
        uint8_t b[32];
        balloon_kdf_d64(pw, 10U, salt, 10U, a);
        balloon_kdf_d64(pw, 10U, salt, 10U, b);
        assert(memcmp(a, b, 32U) == 0);
        salt[0] ^= 0x01U;
        uint8_t c[32];
        balloon_kdf_d64(pw, 10U, salt, 10U, c);
        assert(memcmp(a, c, 32U) != 0);
        pw[0] ^= 0x80U;
        uint8_t d[32];
        balloon_kdf_d64(pw, 10U, salt, 10U, d);
        assert(memcmp(c, d, 32U) != 0);
    }
    return 0;
}
