#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(rsa_oaep_d65_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    rsa_oaep_d65_t key;
    assert(rsa_oaep_d65_init(&key, 2147483647ULL, 2147483629ULL, 65537ULL) == RSA_OAEP_D65_OK);
    for (unsigned t = 0U; t < 6U; ++t) {
        uint8_t msg[2];
        msg[0] = (uint8_t)(t * 31U + 7U);
        msg[1] = (uint8_t)(t * 17U + 3U);
        uint8_t seed[2];
        seed[0] = (uint8_t)(t * 11U + 1U);
        seed[1] = (uint8_t)(t * 13U + 5U);
        uint8_t ct[8];
        uint8_t pt[8];
        size_t ptlen = 0U;
        assert(rsa_oaep_d65_encrypt(&key, msg, 2U, seed, ct, sizeof(ct)) == RSA_OAEP_D65_OK);
        assert(rsa_oaep_d65_decrypt(&key, ct, sizeof(ct), pt, sizeof(pt), &ptlen) == RSA_OAEP_D65_OK);
        assert(ptlen == 2U && memcmp(msg, pt, 2U) == 0);
        uint8_t seed2[2] = {(uint8_t)(seed[0] ^ 1U), seed[1]};
        uint8_t ct2[8];
        assert(rsa_oaep_d65_encrypt(&key, msg, 2U, seed2, ct2, sizeof(ct2)) == RSA_OAEP_D65_OK);
        assert(memcmp(ct, ct2, 8U) != 0);
    }
    return 0;
}
