#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(xtea_feistel_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint32_t k[4] = {1,2,3,4}, p1[2] = {0,0}, p2[2] = {1,0};
    xtea_enc_d1223(p1, k); xtea_enc_d1223(p2, k);
    assert(p1[0] != p2[0] && p1[1] != p2[1]);
    return 0;
}
