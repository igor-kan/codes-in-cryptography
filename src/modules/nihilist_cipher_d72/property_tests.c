#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(nihilist_cipher_d72_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"A", "KEY", "ZYXWVUT"};
    for (size_t t = 0U; t < 3U; ++t) {
        nihilist_cipher_d72_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(nihilist_cipher_d72_init(&cipher, keys[t], kl) == NIHILIST_CIPHER_D72_OK);
        for (size_t len = 1U; len <= 40U; len += 6U) {
            char src[48];
            char enc[144];
            char dec[48];
            for (size_t i = 0U; i < len; ++i) {
                int v = (int)((t * 7U + i * 5U) % 25U);
                src[i] = (v < 9) ? (char)('A' + v) : (char)('A' + v + 1);
            }
            assert(nihilist_cipher_d72_encrypt(&cipher, src, len, enc) == NIHILIST_CIPHER_D72_OK);
            for (size_t i = 0U; i < len * 3U; ++i) assert(enc[i] >= '0' && enc[i] <= '9');
            assert(nihilist_cipher_d72_decrypt(&cipher, enc, len * 3U, dec) == NIHILIST_CIPHER_D72_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
