#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(baconian_cipher_d70_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    baconian_cipher_d70_t cipher;
    assert(baconian_cipher_d70_init(&cipher) == BACONIAN_CIPHER_D70_OK);
    for (size_t len = 1U; len <= 24U; ++len) {
        char src[32];
        char enc[160];
        char dec[32];
        size_t el = 0U;
        size_t dl = 0U;
        for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((len * 3U + i * 7U) % 26U));
        assert(baconian_cipher_d70_encrypt(&cipher, src, len, enc, &el) == BACONIAN_CIPHER_D70_OK);
        assert(el == len * 5U);
        for (size_t i = 0U; i < el; ++i) assert(enc[i] == 'A' || enc[i] == 'B');
        assert(baconian_cipher_d70_decrypt(&cipher, enc, el, dec, &dl) == BACONIAN_CIPHER_D70_OK);
        assert(dl == len && memcmp(src, dec, len) == 0);
    }
    return 0;
}
