#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(bazeries_cipher_d73_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"", "KEY", "PLAYFAIR"};
    const char* nums[3] = {"1", "31", "4729"};
    for (size_t t = 0U; t < 3U; ++t) {
        bazeries_cipher_d73_t cipher;
        size_t kl = 0U;
        size_t nl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        while (nums[t][nl] != (char)0) nl += 1U;
        assert(bazeries_cipher_d73_init(&cipher, keys[t], kl, nums[t], nl) == BAZERIES_CIPHER_D73_OK);
        for (size_t len = 1U; len <= 40U; len += 5U) {
            char src[48];
            char enc[96];
            char dec[48];
            for (size_t i = 0U; i < len; ++i) {
                int v = (int)((t * 7U + i * 3U) % 25U);
                src[i] = (v < 9) ? (char)('A' + v) : (char)('A' + v + 1);
            }
            assert(bazeries_cipher_d73_encrypt(&cipher, src, len, enc) == BAZERIES_CIPHER_D73_OK);
            for (size_t i = 0U; i < len * 2U; ++i) assert(enc[i] >= '1' && enc[i] <= '5');
            assert(bazeries_cipher_d73_decrypt(&cipher, enc, len * 2U, dec) == BAZERIES_CIPHER_D73_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
