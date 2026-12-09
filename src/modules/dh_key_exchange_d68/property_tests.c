#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(dh_key_exchange_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    dh_key_exchange_d68_params_t params;
    assert(dh_key_exchange_d68_init(&params, 1000003ULL, 2ULL) == DH_KEY_EXCHANGE_D68_OK);
    for (uint64_t t = 1U; t <= 20U; ++t) {
        uint64_t a = t * 37U + 1U;
        uint64_t b = t * 91U + 5U;
        uint64_t pa = 0U;
        uint64_t pb = 0U;
        uint64_t sa = 0U;
        uint64_t sb = 0U;
        assert(dh_key_exchange_d68_public(&params, a, &pa) == DH_KEY_EXCHANGE_D68_OK);
        assert(dh_key_exchange_d68_public(&params, b, &pb) == DH_KEY_EXCHANGE_D68_OK);
        assert(dh_key_exchange_d68_shared(&params, a, pb, &sa) == DH_KEY_EXCHANGE_D68_OK);
        assert(dh_key_exchange_d68_shared(&params, b, pa, &sb) == DH_KEY_EXCHANGE_D68_OK);
        assert(sa == sb);
    }
    return 0;
}
