#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(route_spiral_cipher_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t cols[5] = {1U, 2U, 3U, 5U, 8U};
    for (size_t t = 0U; t < 5U; ++t) {
        route_spiral_cipher_d72_t cipher;
        assert(route_spiral_cipher_d72_init(&cipher, cols[t]) == ROUTE_SPIRAL_CIPHER_D72_OK);
        for (size_t len = 1U; len <= 64U; len += 7U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 5U + i * 3U) % 26U));
            assert(route_spiral_cipher_d72_encrypt(&cipher, src, len, enc) == ROUTE_SPIRAL_CIPHER_D72_OK);
            assert(route_spiral_cipher_d72_decrypt(&cipher, enc, len, dec) == ROUTE_SPIRAL_CIPHER_D72_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
