#include "interface.h"

poly_gf256_mul_d1224_err_t poly_gf256_mul_d1224_validate_len(size_t n) {
    if (n == 0) {
        return POLY_GF256_MUL_D1224_ERR_INVALID;
    }
    return POLY_GF256_MUL_D1224_OK;
}
