#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(chaum_pedersen_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    chaum_pedersen_d67_key_t key;
    assert(chaum_pedersen_d67_init(&key, 1000003ULL, 2ULL, 71ULL, 313ULL) == CHAUM_PEDERSEN_D67_OK);
    for (unsigned t = 0U; t < 24U; ++t) {
        uint64_t r = (uint64_t)(t * 104729U + 17U);
        uint64_t c = (uint64_t)(t * 7919U + 5U);
        uint64_t a = 0U;
        uint64_t b = 0U;
        uint64_t s = 0U;
        bool ok = false;
        assert(chaum_pedersen_d67_prove(&key, r, c, &a, &b, &s) == CHAUM_PEDERSEN_D67_OK);
        assert(chaum_pedersen_d67_verify(&key, a, b, c, s, &ok) == CHAUM_PEDERSEN_D67_OK);
        assert(ok);
        ok = true;
        assert(chaum_pedersen_d67_verify(&key, b, a, c, s, &ok) == CHAUM_PEDERSEN_D67_OK);
        assert(!ok);
    }
    return 0;
}
