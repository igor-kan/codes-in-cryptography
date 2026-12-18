#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(autokey_cipher_d71_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[4] = {"A", "KEY", "QUEENLY", "ZYXWVUT"};
    for (size_t t = 0U; t < 4U; ++t) {
        autokey_cipher_d71_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(autokey_cipher_d71_init(&cipher, keys[t], kl) == AUTOKEY_CIPHER_D71_OK);
        for (size_t len = 1U; len <= 64U; len += 7U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 5U + i * 3U) % 26U));
            assert(autokey_cipher_d71_encrypt(&cipher, src, len, enc) == AUTOKEY_CIPHER_D71_OK);
            assert(autokey_cipher_d71_decrypt(&cipher, enc, len, dec) == AUTOKEY_CIPHER_D71_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
