#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(schnorr_zkp_id_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t x = 55555ULL, y = zkp_pow_d1223(ZKP_G, x);
    schnorr_pf_t pf = zkp_prove_d1223(x, 77777ULL, y, 1001ULL);
    pf.s = (pf.s + 1ULL) % ZKP_Q;
    assert(!zkp_verify_d1223(y, 1001ULL, pf));
    return 0;
}
