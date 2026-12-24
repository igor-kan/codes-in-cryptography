#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(simon64_128_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint32_t k[4] = {1,2,3,4}, rk[44], blk[2] = {99, 77};
    simon64_expand_d1224(k, rk);
    simon64_enc_d1224(blk, rk); simon64_dec_d1224(blk, rk);
    assert(blk[0] == 99 && blk[1] == 77);
    return 0;
}
