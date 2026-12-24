#ifndef POLY_GF256_MUL_D1224_ERRORS_H
#define POLY_GF256_MUL_D1224_ERRORS_H

typedef enum poly_gf256_mul_d1224_err {
    POLY_GF256_MUL_D1224_OK = 0,
    POLY_GF256_MUL_D1224_ERR_NULL = -1,
    POLY_GF256_MUL_D1224_ERR_BOUNDS = -2,
    POLY_GF256_MUL_D1224_ERR_INVALID = -3,
    POLY_GF256_MUL_D1224_ERR_OVERFLOW = -4,
    POLY_GF256_MUL_D1224_ERR_INVARIANT = -5
} poly_gf256_mul_d1224_err_t;



static inline const char* poly_gf256_mul_d1224_err_str(poly_gf256_mul_d1224_err_t err) {
    switch (err) {
        case POLY_GF256_MUL_D1224_OK: return "ok";
        case POLY_GF256_MUL_D1224_ERR_NULL: return "null pointer supplied";
        case POLY_GF256_MUL_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case POLY_GF256_MUL_D1224_ERR_INVALID: return "domain precondition violated";
        case POLY_GF256_MUL_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case POLY_GF256_MUL_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* POLY_GF256_MUL_D1224_ERRORS_H */
