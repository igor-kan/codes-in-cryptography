#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(salsa20_core_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint32_t a[16], b[16], oa[16], ob[16];
    memset(a, 0, sizeof(a)); memset(b, 0, sizeof(b)); b[7] = 1U;
    salsa20_core_d1224(a, oa); salsa20_core_d1224(b, ob);
    assert(oa[0] != ob[0]);
    return 0;
}
