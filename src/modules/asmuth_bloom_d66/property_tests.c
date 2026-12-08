#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(asmuth_bloom_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    asmuth_bloom_d66_params_t params;
    asmuth_bloom_d66_init(&params);
    for (uint32_t secret = 0U; secret < 20U; ++secret) {
        asmuth_bloom_d66_shares_t shares;
        assert(asmuth_bloom_d66_split(&params, secret, (uint64_t)(secret * 1234U + 7U), &shares) == ASMUTH_BLOOM_D66_OK);
        uint32_t idx[3];
        uint32_t val[3];
        idx[0] = secret % 3U;
        idx[1] = 3U;
        idx[2] = 4U;
        val[0] = shares.share[idx[0]];
        val[1] = shares.share[3];
        val[2] = shares.share[4];
        uint32_t got = 0U;
        assert(asmuth_bloom_d66_reconstruct(&params, idx, val, 3U, &got) == ASMUTH_BLOOM_D66_OK);
        assert(got == secret);
    }
    return 0;
}
