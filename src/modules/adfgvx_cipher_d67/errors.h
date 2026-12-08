#ifndef ADFGVX_CIPHER_D67_ERRORS_H
#define ADFGVX_CIPHER_D67_ERRORS_H

typedef enum adfgvx_cipher_d67_err {
    ADFGVX_CIPHER_D67_OK = 0,
    ADFGVX_CIPHER_D67_ERR_NULL = -1,
    ADFGVX_CIPHER_D67_ERR_BOUNDS = -2,
    ADFGVX_CIPHER_D67_ERR_INVALID = -3,
    ADFGVX_CIPHER_D67_ERR_OVERFLOW = -4,
    ADFGVX_CIPHER_D67_ERR_INVARIANT = -5
} adfgvx_cipher_d67_err_t;



static inline const char* adfgvx_cipher_d67_err_str(adfgvx_cipher_d67_err_t err) {
    switch (err) {
        case ADFGVX_CIPHER_D67_OK: return "ok";
        case ADFGVX_CIPHER_D67_ERR_NULL: return "null pointer supplied";
        case ADFGVX_CIPHER_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ADFGVX_CIPHER_D67_ERR_INVALID: return "domain precondition violated";
        case ADFGVX_CIPHER_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ADFGVX_CIPHER_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ADFGVX_CIPHER_D67_ERRORS_H */
