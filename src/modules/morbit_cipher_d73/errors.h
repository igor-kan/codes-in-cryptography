#ifndef MORBIT_CIPHER_D73_ERRORS_H
#define MORBIT_CIPHER_D73_ERRORS_H

typedef enum morbit_cipher_d73_err {
    MORBIT_CIPHER_D73_OK = 0,
    MORBIT_CIPHER_D73_ERR_NULL = -1,
    MORBIT_CIPHER_D73_ERR_BOUNDS = -2,
    MORBIT_CIPHER_D73_ERR_INVALID = -3,
    MORBIT_CIPHER_D73_ERR_OVERFLOW = -4,
    MORBIT_CIPHER_D73_ERR_INVARIANT = -5
} morbit_cipher_d73_err_t;



static inline const char* morbit_cipher_d73_err_str(morbit_cipher_d73_err_t err) {
    switch (err) {
        case MORBIT_CIPHER_D73_OK: return "ok";
        case MORBIT_CIPHER_D73_ERR_NULL: return "null pointer supplied";
        case MORBIT_CIPHER_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case MORBIT_CIPHER_D73_ERR_INVALID: return "domain precondition violated";
        case MORBIT_CIPHER_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case MORBIT_CIPHER_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* MORBIT_CIPHER_D73_ERRORS_H */
