#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(trithemius_cipher_d71_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t starts[4] = {0U, 1U, 7U, 25U};
    for (size_t t = 0U; t < 4U; ++t) {
        trithemius_cipher_d71_t cipher;
        assert(trithemius_cipher_d71_init(&cipher, starts[t]) == TRITHEMIUS_CIPHER_D71_OK);
        for (size_t len = 1U; len <= 50U; len += 6U) {
            char src[56];
            char enc[56];
            char dec[56];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 13U + i * 7U) % 26U));
            assert(trithemius_cipher_d71_encrypt(&cipher, src, len, enc) == TRITHEMIUS_CIPHER_D71_OK);
            assert(trithemius_cipher_d71_decrypt(&cipher, enc, len, dec) == TRITHEMIUS_CIPHER_D71_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
