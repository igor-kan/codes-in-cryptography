#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(speck64_128_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint32_t k[4] = {5,6,7,8}, rk[27], blk[2] = {42, 99};
    speck64_expand_d1223(k, rk);
    speck64_enc_d1223(blk, rk); speck64_dec_d1223(blk, rk);
    assert(blk[0] == 42 && blk[1] == 99);
    return 0;
}
