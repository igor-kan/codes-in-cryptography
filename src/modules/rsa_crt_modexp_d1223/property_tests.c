#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(rsa_crt_modexp_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t p = 101ULL, q = 113ULL, qinv = 59ULL;
    for (uint64_t m = 2; m < 40; ++m) {
        assert(crt_pow_d1223(m, 29ULL, p, q, qinv) == mod_pow_g_d1223(m, 29ULL, p * q));
    }
    return 0;
}
