#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(gronfeld_cipher_d70_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[4] = {"0", "9", "31415", "271828"};
    for (size_t t = 0U; t < 4U; ++t) {
        gronfeld_cipher_d70_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(gronfeld_cipher_d70_init(&cipher, keys[t], kl) == GRONFELD_CIPHER_D70_OK);
        for (size_t len = 1U; len <= 40U; len += 6U) {
            char src[48];
            char enc[48];
            char dec[48];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 11U + i * 5U) % 26U));
            assert(gronfeld_cipher_d70_encrypt(&cipher, src, len, enc) == GRONFELD_CIPHER_D70_OK);
            assert(gronfeld_cipher_d70_decrypt(&cipher, enc, len, dec) == GRONFELD_CIPHER_D70_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
