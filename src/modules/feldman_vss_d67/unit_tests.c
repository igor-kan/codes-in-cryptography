#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(feldman_vss_d67_validate_len(1) == FELDMAN_VSS_D67_OK);
    feldman_vss_d67_params_t params;
    feldman_vss_d67_shares_t shares;
    feldman_vss_d67_comms_t comms;
    assert(feldman_vss_d67_init(&params, 607ULL, 101ULL, 2ULL, 3U, 5U) == FELDMAN_VSS_D67_OK);
    assert(params.g == 64ULL && params.t == 3U && params.n == 5U);
    assert(feldman_vss_d67_split(&params, 42U, 999ULL, &shares, &comms) == FELDMAN_VSS_D67_OK);
    bool ok = false;
    for (uint32_t i = 0U; i < shares.count; ++i) {
        assert(feldman_vss_d67_verify_share(&params, &comms, i + 1U, shares.share[i], &ok) == FELDMAN_VSS_D67_OK);
        assert(ok);
    }
    uint32_t tampered = (shares.share[0] + 1U) % (uint32_t)params.order_q;
    assert(feldman_vss_d67_verify_share(&params, &comms, 1U, tampered, &ok) == FELDMAN_VSS_D67_OK);
    assert(!ok);
    uint32_t idx0[3] = {1U, 2U, 3U};
    uint32_t val0[3] = {shares.share[0], shares.share[1], shares.share[2]};
    uint32_t got = 0U;
    assert(feldman_vss_d67_reconstruct(&params, idx0, val0, 3U, &got) == FELDMAN_VSS_D67_OK);
    assert(got == 42U);
    uint32_t idx1[3] = {3U, 4U, 5U};
    uint32_t val1[3] = {shares.share[2], shares.share[3], shares.share[4]};
    assert(feldman_vss_d67_reconstruct(&params, idx1, val1, 3U, &got) == FELDMAN_VSS_D67_OK);
    assert(got == 42U);
    assert(feldman_vss_d67_verify_guard(true) == FELDMAN_VSS_D67_OK);
    return 0;
}
