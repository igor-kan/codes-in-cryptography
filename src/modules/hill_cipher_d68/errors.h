#ifndef HILL_CIPHER_D68_ERRORS_H
#define HILL_CIPHER_D68_ERRORS_H

typedef enum hill_cipher_d68_err {
    HILL_CIPHER_D68_OK = 0,
    HILL_CIPHER_D68_ERR_NULL = -1,
    HILL_CIPHER_D68_ERR_BOUNDS = -2,
    HILL_CIPHER_D68_ERR_INVALID = -3,
    HILL_CIPHER_D68_ERR_OVERFLOW = -4,
    HILL_CIPHER_D68_ERR_INVARIANT = -5
} hill_cipher_d68_err_t;



static inline const char* hill_cipher_d68_err_str(hill_cipher_d68_err_t err) {
    switch (err) {
        case HILL_CIPHER_D68_OK: return "ok";
        case HILL_CIPHER_D68_ERR_NULL: return "null pointer supplied";
        case HILL_CIPHER_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case HILL_CIPHER_D68_ERR_INVALID: return "domain precondition violated";
        case HILL_CIPHER_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case HILL_CIPHER_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* HILL_CIPHER_D68_ERRORS_H */
