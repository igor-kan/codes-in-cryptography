#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(winternitz_ots_d65_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (unsigned t = 0U; t < 4U; ++t) {
        uint8_t seed[32];
        for (size_t i = 0U; i < 32U; ++i) seed[i] = (uint8_t)(t * 43U + i * 5U + 2U);
        wots_key_d65_t key;
        wots_keygen_d65(&key, seed);
        uint8_t msg[7];
        for (size_t i = 0U; i < 7U; ++i) msg[i] = (uint8_t)(t * 19U + i * 11U + 1U);
        wots_sig_d65_t sig;
        wots_sign_d65(&key, msg, 7U, sig);
        assert(wots_verify_d65(&key, msg, 7U, sig) == 1);
        sig[3][5] ^= 0x80U;
        assert(wots_verify_d65(&key, msg, 7U, sig) == 0);
        msg[0] ^= 0x01U;
        assert(wots_verify_d65(&key, msg, 7U, sig) == 0);
    }
    return 0;
}
