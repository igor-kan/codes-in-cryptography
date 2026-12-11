#ifndef AFFINE_CIPHER_D69_ERRORS_H
#define AFFINE_CIPHER_D69_ERRORS_H

typedef enum affine_cipher_d69_err {
    AFFINE_CIPHER_D69_OK = 0,
    AFFINE_CIPHER_D69_ERR_NULL = -1,
    AFFINE_CIPHER_D69_ERR_BOUNDS = -2,
    AFFINE_CIPHER_D69_ERR_INVALID = -3,
    AFFINE_CIPHER_D69_ERR_OVERFLOW = -4,
    AFFINE_CIPHER_D69_ERR_INVARIANT = -5
} affine_cipher_d69_err_t;



static inline const char* affine_cipher_d69_err_str(affine_cipher_d69_err_t err) {
    switch (err) {
        case AFFINE_CIPHER_D69_OK: return "ok";
        case AFFINE_CIPHER_D69_ERR_NULL: return "null pointer supplied";
        case AFFINE_CIPHER_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case AFFINE_CIPHER_D69_ERR_INVALID: return "domain precondition violated";
        case AFFINE_CIPHER_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case AFFINE_CIPHER_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* AFFINE_CIPHER_D69_ERRORS_H */
