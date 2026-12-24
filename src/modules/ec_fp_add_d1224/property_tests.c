#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(ec_fp_add_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    ec_pt_t g = {5ULL, 1ULL, false};
    ec_pt_t id = ec_mul_d1224(g, 19ULL, 2ULL, 17ULL);
    assert(id.inf);
    return 0;
}
