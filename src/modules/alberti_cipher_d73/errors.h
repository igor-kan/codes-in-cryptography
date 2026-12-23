#ifndef ALBERTI_CIPHER_D73_ERRORS_H
#define ALBERTI_CIPHER_D73_ERRORS_H

typedef enum alberti_cipher_d73_err {
    ALBERTI_CIPHER_D73_OK = 0,
    ALBERTI_CIPHER_D73_ERR_NULL = -1,
    ALBERTI_CIPHER_D73_ERR_BOUNDS = -2,
    ALBERTI_CIPHER_D73_ERR_INVALID = -3,
    ALBERTI_CIPHER_D73_ERR_OVERFLOW = -4,
    ALBERTI_CIPHER_D73_ERR_INVARIANT = -5
} alberti_cipher_d73_err_t;



static inline const char* alberti_cipher_d73_err_str(alberti_cipher_d73_err_t err) {
    switch (err) {
        case ALBERTI_CIPHER_D73_OK: return "ok";
        case ALBERTI_CIPHER_D73_ERR_NULL: return "null pointer supplied";
        case ALBERTI_CIPHER_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ALBERTI_CIPHER_D73_ERR_INVALID: return "domain precondition violated";
        case ALBERTI_CIPHER_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ALBERTI_CIPHER_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ALBERTI_CIPHER_D73_ERRORS_H */
