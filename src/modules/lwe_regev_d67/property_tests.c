#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(lwe_regev_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    lwe_regev_d67_key_t key;
    assert(lwe_regev_d67_init(&key, 4093U, 777ULL) == LWE_REGEV_D67_OK);
    uint32_t ct[LWE_REGEV_D67_N + 1U];
    for (unsigned t = 0U; t < 28U; ++t) {
        uint8_t want = (uint8_t)(t & 1U);
        uint8_t got = (uint8_t)(1U - want);
        assert(lwe_regev_d67_encrypt(&key, want, (uint64_t)(t * 131U + 7U), ct) == LWE_REGEV_D67_OK);
        assert(lwe_regev_d67_decrypt(&key, ct, &got) == LWE_REGEV_D67_OK);
        assert(got == want);
    }
    return 0;
}
