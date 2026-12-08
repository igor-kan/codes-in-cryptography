#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(adfgvx_cipher_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char alpha[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (size_t klen = 1U; klen <= 6U; ++klen) {
        adfgvx_cipher_d67_t cipher;
        char tkey[8] = "QAZWSX";
        tkey[klen] = 0;
        assert(adfgvx_cipher_d67_init(&cipher, "FIELD", tkey) == ADFGVX_CIPHER_D67_OK);
        for (size_t len = 1U; len <= 32U; len += 5U) {
            char src[40];
            char enc[40];
            char dec[40];
            uint32_t s = 0x12345678U + (uint32_t)len + (uint32_t)klen;
            for (size_t i = 0U; i < len; ++i) {
                s = s * 1664525U + 1013904223U;
                src[i] = alpha[(s >> 27) % 36U];
            }
            assert(adfgvx_cipher_d67_encrypt(&cipher, src, len, enc) == ADFGVX_CIPHER_D67_OK);
            assert(adfgvx_cipher_d67_decrypt(&cipher, enc, len * 2U, dec) == ADFGVX_CIPHER_D67_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
