#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(ec_fp_add_d1224_validate_len(1) == EC_FP_ADD_D1224_OK);
    ec_pt_t g = {5ULL, 1ULL, false};
    ec_pt_t p1 = ec_mul_d1224(g, 3ULL, 2ULL, 17ULL);
    ec_pt_t p2 = ec_mul_d1224(g, 5ULL, 2ULL, 17ULL);
    ec_pt_t sum = ec_add_d1224(p1, p2, 2ULL, 17ULL);
    ec_pt_t p8 = ec_mul_d1224(g, 8ULL, 2ULL, 17ULL);
    assert(sum.x == p8.x && sum.y == p8.y && sum.inf == p8.inf);
    assert(ec_fp_add_d1224_verify_guard(true) == EC_FP_ADD_D1224_OK);
    return 0;
}
