#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(morbit_cipher_d73_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"", "MORBITKEY", "ZYXWVUT"};
    for (size_t t = 0U; t < 3U; ++t) {
        morbit_cipher_d73_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(morbit_cipher_d73_init(&cipher, keys[t], kl) == MORBIT_CIPHER_D73_OK);
        for (size_t len = 1U; len <= 40U; len += 5U) {
            char src[48];
            char enc[96];
            char dec[48];
            size_t el = 0U;
            size_t dl = 0U;
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 7U + i * 5U) % 26U));
            assert(morbit_cipher_d73_encrypt(&cipher, src, len, enc, &el) == MORBIT_CIPHER_D73_OK);
            assert(el > 0U && el <= 96U);
            for (size_t i = 0U; i < el; ++i) assert(enc[i] >= '1' && enc[i] <= '9');
            assert(morbit_cipher_d73_decrypt(&cipher, enc, el, dec, &dl) == MORBIT_CIPHER_D73_OK);
            assert(dl == len && memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
