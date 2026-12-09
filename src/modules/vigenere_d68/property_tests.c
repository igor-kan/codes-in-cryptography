#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(vigenere_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    vigenere_d68_key_t key;
    assert(vigenere_d68_init(&key, "CRYPTODAY", 9U) == VIGENERE_D68_OK);
    for (size_t t = 0U; t < 24U; ++t) {
        char src[48];
        char enc[48];
        char dec[48];
        size_t len = (t % 8U) + 1U;
        for (size_t i = 0U; i < len; ++i) {
            src[i] = (char)('A' + (char)((t * 7U + i * 3U) % 26U));
        }
        assert(vigenere_d68_encrypt(&key, src, len, enc) == VIGENERE_D68_OK);
        assert(vigenere_d68_decrypt(&key, enc, len, dec) == VIGENERE_D68_OK);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
