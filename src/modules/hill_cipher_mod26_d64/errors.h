#ifndef HILL_CIPHER_MOD26_D64_ERRORS_H
#define HILL_CIPHER_MOD26_D64_ERRORS_H

typedef enum hill_cipher_mod26_d64_err {
    HILL_CIPHER_MOD26_D64_OK = 0,
    HILL_CIPHER_MOD26_D64_ERR_NULL = -1,
    HILL_CIPHER_MOD26_D64_ERR_BOUNDS = -2,
    HILL_CIPHER_MOD26_D64_ERR_INVALID = -3,
    HILL_CIPHER_MOD26_D64_ERR_OVERFLOW = -4,
    HILL_CIPHER_MOD26_D64_ERR_INVARIANT = -5
} hill_cipher_mod26_d64_err_t;



static inline const char* hill_cipher_mod26_d64_err_str(hill_cipher_mod26_d64_err_t err) {
    switch (err) {
        case HILL_CIPHER_MOD26_D64_OK: return "ok";
        case HILL_CIPHER_MOD26_D64_ERR_NULL: return "null pointer supplied";
        case HILL_CIPHER_MOD26_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case HILL_CIPHER_MOD26_D64_ERR_INVALID: return "domain precondition violated";
        case HILL_CIPHER_MOD26_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case HILL_CIPHER_MOD26_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* HILL_CIPHER_MOD26_D64_ERRORS_H */
