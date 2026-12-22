#ifndef NIHILIST_CIPHER_D72_ERRORS_H
#define NIHILIST_CIPHER_D72_ERRORS_H

typedef enum nihilist_cipher_d72_err {
    NIHILIST_CIPHER_D72_OK = 0,
    NIHILIST_CIPHER_D72_ERR_NULL = -1,
    NIHILIST_CIPHER_D72_ERR_BOUNDS = -2,
    NIHILIST_CIPHER_D72_ERR_INVALID = -3,
    NIHILIST_CIPHER_D72_ERR_OVERFLOW = -4,
    NIHILIST_CIPHER_D72_ERR_INVARIANT = -5
} nihilist_cipher_d72_err_t;



static inline const char* nihilist_cipher_d72_err_str(nihilist_cipher_d72_err_t err) {
    switch (err) {
        case NIHILIST_CIPHER_D72_OK: return "ok";
        case NIHILIST_CIPHER_D72_ERR_NULL: return "null pointer supplied";
        case NIHILIST_CIPHER_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case NIHILIST_CIPHER_D72_ERR_INVALID: return "domain precondition violated";
        case NIHILIST_CIPHER_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case NIHILIST_CIPHER_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* NIHILIST_CIPHER_D72_ERRORS_H */
