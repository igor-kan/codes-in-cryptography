#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(elgamal_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    elgamal_d68_key_t key;
    assert(elgamal_d68_init(&key, 1000003ULL, 2ULL, 54321ULL) == ELGAMAL_D68_OK);
    for (uint64_t t = 1U; t <= 20U; ++t) {
        elgamal_d68_cipher_t ct;
        uint64_t got = 0U;
        uint64_t msg = (t * 104729ULL) % (key.p - 1U) + 1U;
        uint64_t k = (t * 7919ULL) % (key.p - 2U) + 1U;
        assert(elgamal_d68_encrypt(&key, msg, k, &ct) == ELGAMAL_D68_OK);
        assert(elgamal_d68_decrypt(&key, &ct, &got) == ELGAMAL_D68_OK);
        assert(got == msg);
    }
    return 0;
}
