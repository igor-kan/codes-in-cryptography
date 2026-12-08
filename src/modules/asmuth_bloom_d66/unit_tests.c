#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(asmuth_bloom_d66_validate_len(1) == ASMUTH_BLOOM_D66_OK);
    asmuth_bloom_d66_params_t params;
    asmuth_bloom_d66_shares_t shares;
    asmuth_bloom_d66_init(&params);
    assert(params.m0 == 257U && params.threshold == 3U && params.n == 5U);
    assert(asmuth_bloom_d66_split(&params, 42U, 777ULL, &shares) == ASMUTH_BLOOM_D66_OK);
    const uint32_t expect[5] = {958U,170U,7U,636U,748U};
    assert(memcmp(shares.share, expect, 5U * sizeof(uint32_t)) == 0);
    uint32_t got = 0U;
    uint32_t idx0[3] = {0U,1U,2U};
    uint32_t val0[3] = {shares.share[0],shares.share[1],shares.share[2]};
    assert(asmuth_bloom_d66_reconstruct(&params, idx0, val0, 3U, &got) == ASMUTH_BLOOM_D66_OK);
    assert(got == 42U);
    uint32_t idx1[3] = {2U,3U,4U};
    uint32_t val1[3] = {shares.share[2],shares.share[3],shares.share[4]};
    assert(asmuth_bloom_d66_reconstruct(&params, idx1, val1, 3U, &got) == ASMUTH_BLOOM_D66_OK);
    assert(got == 42U);
    uint32_t idx2[3] = {0U,2U,4U};
    uint32_t val2[3] = {shares.share[0],shares.share[2],shares.share[4]};
    assert(asmuth_bloom_d66_reconstruct(&params, idx2, val2, 3U, &got) == ASMUTH_BLOOM_D66_OK);
    assert(got == 42U);
    assert(asmuth_bloom_d66_verify_guard(true) == ASMUTH_BLOOM_D66_OK);
    return 0;
}
