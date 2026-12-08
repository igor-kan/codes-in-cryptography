#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(trifid_cipher_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (size_t period = 1U; period <= 8U; ++period) {
        trifid_cipher_d66_t cipher;
        assert(trifid_cipher_d66_init(&cipher, "CRYPT", period) == TRIFID_CIPHER_D66_OK);
        for (size_t len = 1U; len <= 32U; len += 5U) {
            char src[40];
            char enc[40];
            char dec[40];
            uint32_t s = 0x9e3779b9U + (uint32_t)len;
            for (size_t i = 0U; i < len; ++i) {
                s = s * 1664525U + 1013904223U;
                src[i] = (char)('A' + (s >> 28) % 26U);
            }
            assert(trifid_cipher_d66_encrypt(&cipher, src, len, enc) == TRIFID_CIPHER_D66_OK);
            assert(trifid_cipher_d66_decrypt(&cipher, enc, len, dec) == TRIFID_CIPHER_D66_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
