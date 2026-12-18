#ifndef BEAUFORT_CIPHER_D71_ERRORS_H
#define BEAUFORT_CIPHER_D71_ERRORS_H

typedef enum beaufort_cipher_d71_err {
    BEAUFORT_CIPHER_D71_OK = 0,
    BEAUFORT_CIPHER_D71_ERR_NULL = -1,
    BEAUFORT_CIPHER_D71_ERR_BOUNDS = -2,
    BEAUFORT_CIPHER_D71_ERR_INVALID = -3,
    BEAUFORT_CIPHER_D71_ERR_OVERFLOW = -4,
    BEAUFORT_CIPHER_D71_ERR_INVARIANT = -5
} beaufort_cipher_d71_err_t;



static inline const char* beaufort_cipher_d71_err_str(beaufort_cipher_d71_err_t err) {
    switch (err) {
        case BEAUFORT_CIPHER_D71_OK: return "ok";
        case BEAUFORT_CIPHER_D71_ERR_NULL: return "null pointer supplied";
        case BEAUFORT_CIPHER_D71_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BEAUFORT_CIPHER_D71_ERR_INVALID: return "domain precondition violated";
        case BEAUFORT_CIPHER_D71_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BEAUFORT_CIPHER_D71_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BEAUFORT_CIPHER_D71_ERRORS_H */
