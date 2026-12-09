#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(hill_cipher_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char alpha[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    hill_cipher_d68_key_t key;
    assert(hill_cipher_d68_init(&key, 3, 3, 2, 5) == HILL_CIPHER_D68_OK);
    for (size_t t = 0U; t < 16U; ++t) {
        char src[32];
        char enc[32];
        char dec[32];
        size_t len = ((t % 8U) + 1U) * 2U;
        for (size_t i = 0U; i < len; ++i) src[i] = alpha[(t * 11U + i * 7U) % 26U];
        assert(hill_cipher_d68_encrypt(&key, src, len, enc) == HILL_CIPHER_D68_OK);
        assert(hill_cipher_d68_decrypt(&key, enc, len, dec) == HILL_CIPHER_D68_OK);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
