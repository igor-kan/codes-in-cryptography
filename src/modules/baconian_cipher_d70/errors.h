#ifndef BACONIAN_CIPHER_D70_ERRORS_H
#define BACONIAN_CIPHER_D70_ERRORS_H

typedef enum baconian_cipher_d70_err {
    BACONIAN_CIPHER_D70_OK = 0,
    BACONIAN_CIPHER_D70_ERR_NULL = -1,
    BACONIAN_CIPHER_D70_ERR_BOUNDS = -2,
    BACONIAN_CIPHER_D70_ERR_INVALID = -3,
    BACONIAN_CIPHER_D70_ERR_OVERFLOW = -4,
    BACONIAN_CIPHER_D70_ERR_INVARIANT = -5
} baconian_cipher_d70_err_t;



static inline const char* baconian_cipher_d70_err_str(baconian_cipher_d70_err_t err) {
    switch (err) {
        case BACONIAN_CIPHER_D70_OK: return "ok";
        case BACONIAN_CIPHER_D70_ERR_NULL: return "null pointer supplied";
        case BACONIAN_CIPHER_D70_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BACONIAN_CIPHER_D70_ERR_INVALID: return "domain precondition violated";
        case BACONIAN_CIPHER_D70_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BACONIAN_CIPHER_D70_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BACONIAN_CIPHER_D70_ERRORS_H */
