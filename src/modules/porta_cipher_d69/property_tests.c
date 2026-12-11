#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(porta_cipher_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[6] = {"A", "C", "G", "K", "Q", "Y"};
    for (size_t k = 0U; k < 6U; ++k) {
        porta_cipher_d69_t cipher;
        assert(porta_cipher_d69_init(&cipher, keys[k], 1U) == PORTA_CIPHER_D69_OK);
        for (size_t len = 1U; len <= 40U; len += 7U) {
            char src[48];
            char enc[48];
            char dec[48];
            char twice[48];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((k * 11U + i * 5U) % 26U));
            assert(porta_cipher_d69_encrypt(&cipher, src, len, enc) == PORTA_CIPHER_D69_OK);
            assert(porta_cipher_d69_decrypt(&cipher, enc, len, dec) == PORTA_CIPHER_D69_OK);
            assert(memcmp(src, dec, len) == 0);
            assert(porta_cipher_d69_encrypt(&cipher, enc, len, twice) == PORTA_CIPHER_D69_OK);
            assert(memcmp(src, twice, len) == 0);
            for (size_t i = 0U; i < len; ++i) assert(enc[i] >= 'A' && enc[i] <= 'Z');
        }
    }
    return 0;
}
