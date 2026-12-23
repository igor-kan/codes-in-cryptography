#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(schnorr_zkp_id_d1223_validate_len(1) == SCHNORR_ZKP_ID_D1223_OK);
    uint64_t x = 987654321ULL, k = 123456789ULL;
    uint64_t y = zkp_pow_d1223(ZKP_G, x);
    schnorr_pf_t pf = zkp_prove_d1223(x, k, y, 42ULL);
    assert(zkp_verify_d1223(y, 42ULL, pf));
    assert(!zkp_verify_d1223(y, 43ULL, pf));
    assert(schnorr_zkp_id_d1223_verify_guard(true) == SCHNORR_ZKP_ID_D1223_OK);
    return 0;
}
