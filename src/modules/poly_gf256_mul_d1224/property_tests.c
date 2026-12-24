#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(poly_gf256_mul_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (int x = 1; x < 256; ++x) {
        uint8_t inv = gf256_inv_d1224((uint8_t)x);
        assert(gf256_mul_d1224((uint8_t)x, inv) == 1U);
    }
    return 0;
}
