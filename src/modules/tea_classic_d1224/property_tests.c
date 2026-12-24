#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(tea_classic_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint32_t k[4] = {1,2,3,4}; uint32_t a[2] = {0,0}, b[2] = {0,1};
    tea_enc_d1224(a, k); tea_enc_d1224(b, k);
    assert(a[0] != b[0] && a[1] != b[1]);
    return 0;
}
