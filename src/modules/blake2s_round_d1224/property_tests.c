#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(blake2s_round_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t a[4] = {1,2,3,4}, b[4] = {1,2,3,5};
    uint8_t da[32], db[32];
    blake2s_256_d1224(a, 4, da); blake2s_256_d1224(b, 4, db);
    assert(memcmp(da, db, 32) != 0);
    return 0;
}
