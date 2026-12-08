#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(feldman_vss_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    feldman_vss_d67_params_t params;
    assert(feldman_vss_d67_init(&params, 607ULL, 101ULL, 2ULL, 3U, 5U) == FELDMAN_VSS_D67_OK);
    for (uint32_t secret = 0U; secret < 20U; ++secret) {
        feldman_vss_d67_shares_t shares;
        feldman_vss_d67_comms_t comms;
        assert(feldman_vss_d67_split(&params, secret, (uint64_t)(secret * 8191U + 3U), &shares, &comms) == FELDMAN_VSS_D67_OK);
        bool ok = false;
        for (uint32_t i = 0U; i < shares.count; ++i) {
            assert(feldman_vss_d67_verify_share(&params, &comms, i + 1U, shares.share[i], &ok) == FELDMAN_VSS_D67_OK);
            assert(ok);
        }
        uint32_t idx[3];
        uint32_t val[3];
        idx[0] = secret % 3U + 1U;
        idx[1] = 4U;
        idx[2] = 5U;
        val[0] = shares.share[idx[0] - 1U];
        val[1] = shares.share[3];
        val[2] = shares.share[4];
        uint32_t got = 0U;
        assert(feldman_vss_d67_reconstruct(&params, idx, val, 3U, &got) == FELDMAN_VSS_D67_OK);
        assert(got == secret);
    }
    return 0;
}
