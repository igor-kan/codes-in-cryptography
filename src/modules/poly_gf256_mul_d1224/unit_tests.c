#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(poly_gf256_mul_d1224_validate_len(1) == POLY_GF256_MUL_D1224_OK);
    assert(gf256_mul_d1224(0x57U, 0x83U) == 0xc1U);
    assert(gf256_inv_d1224(0x00U) == 0x00U);
    assert(poly_gf256_mul_d1224_verify_guard(true) == POLY_GF256_MUL_D1224_OK);
    return 0;
}
