#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(foursquare_cipher_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* alpha = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
    const char* keys[3] = {"CRYPTO", "GRAPHY", "ZEBRAS"};
    for (size_t t = 0U; t < 12U; ++t) {
        foursquare_cipher_d69_t cipher;
        assert(foursquare_cipher_d69_init(&cipher, keys[t % 3U], 6U, keys[(t + 1U) % 3U], 6U) == FOURSQUARE_CIPHER_D69_OK);
        size_t len = ((t % 12U) + 1U) * 2U;
        char src[40];
        char enc[40];
        char dec[40];
        for (size_t i = 0U; i < len; ++i) src[i] = alpha[(t * 5U + i * 3U) % 25U];
        assert(foursquare_cipher_d69_encrypt(&cipher, src, len, enc) == FOURSQUARE_CIPHER_D69_OK);
        assert(foursquare_cipher_d69_decrypt(&cipher, enc, len, dec) == FOURSQUARE_CIPHER_D69_OK);
        assert(memcmp(src, dec, len) == 0);
        for (size_t i = 0U; i < len; ++i) assert(enc[i] >= 'A' && enc[i] <= 'Z');
    }
    return 0;
}
