#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(benaloh_homomorphic_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    benaloh_homomorphic_d67_key_t key;
    assert(benaloh_homomorphic_d67_init(&key, 113ULL, 131ULL, 7U) == BENALOH_HOMOMORPHIC_D67_OK);
    uint64_t state = 0x9e3779b97f4a7c15ULL;
    for (unsigned t = 0U; t < 20U; ++t) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        uint32_t a = (uint32_t)(state % 7ULL);
        uint32_t b = (uint32_t)((state >> 8) % 7ULL);
        uint64_t ca = 0U;
        uint64_t cb = 0U;
        uint64_t cc = 0U;
        uint32_t got = 0U;
        assert(benaloh_homomorphic_d67_encrypt(&key, a, (state >> 16) % 1000U + 2U, &ca) == BENALOH_HOMOMORPHIC_D67_OK);
        assert(benaloh_homomorphic_d67_encrypt(&key, b, (state >> 24) % 1000U + 2U, &cb) == BENALOH_HOMOMORPHIC_D67_OK);
        assert(benaloh_homomorphic_d67_add(&key, ca, cb, &cc) == BENALOH_HOMOMORPHIC_D67_OK);
        assert(benaloh_homomorphic_d67_decrypt(&key, cc, &got) == BENALOH_HOMOMORPHIC_D67_OK);
        assert(got == (a + b) % 7U);
    }
    return 0;
}
