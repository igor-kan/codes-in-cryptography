#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(beaufort_cipher_d71_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[4] = {"A", "KEY", "FORTIFICATION", "ZYXWVUT"};
    for (size_t t = 0U; t < 4U; ++t) {
        beaufort_cipher_d71_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(beaufort_cipher_d71_init(&cipher, keys[t], kl) == BEAUFORT_CIPHER_D71_OK);
        for (size_t len = 1U; len <= 64U; len += 7U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 9U + i * 5U) % 26U));
            assert(beaufort_cipher_d71_encrypt(&cipher, src, len, enc) == BEAUFORT_CIPHER_D71_OK);
            assert(beaufort_cipher_d71_decrypt(&cipher, enc, len, dec) == BEAUFORT_CIPHER_D71_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
