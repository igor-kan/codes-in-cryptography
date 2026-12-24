#include "interface.h"

poly_gf256_mul_d1224_err_t poly_gf256_mul_d1224_verify_guard(bool cond) {
    if (!cond) {
        return POLY_GF256_MUL_D1224_ERR_INVARIANT;
    }
    return POLY_GF256_MUL_D1224_OK;
}
