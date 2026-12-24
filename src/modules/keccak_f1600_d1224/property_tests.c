#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(keccak_f1600_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t a[25], b[25]; memset(a, 0, sizeof(a)); memset(b, 0, sizeof(b)); b[0] = 1ULL;
    keccak_f1600_d1224(a); keccak_f1600_d1224(b);
    assert(a[0] != b[0] && a[12] != b[12]);
    return 0;
}
