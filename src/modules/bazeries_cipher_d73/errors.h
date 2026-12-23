#ifndef BAZERIES_CIPHER_D73_ERRORS_H
#define BAZERIES_CIPHER_D73_ERRORS_H

typedef enum bazeries_cipher_d73_err {
    BAZERIES_CIPHER_D73_OK = 0,
    BAZERIES_CIPHER_D73_ERR_NULL = -1,
    BAZERIES_CIPHER_D73_ERR_BOUNDS = -2,
    BAZERIES_CIPHER_D73_ERR_INVALID = -3,
    BAZERIES_CIPHER_D73_ERR_OVERFLOW = -4,
    BAZERIES_CIPHER_D73_ERR_INVARIANT = -5
} bazeries_cipher_d73_err_t;



static inline const char* bazeries_cipher_d73_err_str(bazeries_cipher_d73_err_t err) {
    switch (err) {
        case BAZERIES_CIPHER_D73_OK: return "ok";
        case BAZERIES_CIPHER_D73_ERR_NULL: return "null pointer supplied";
        case BAZERIES_CIPHER_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BAZERIES_CIPHER_D73_ERR_INVALID: return "domain precondition violated";
        case BAZERIES_CIPHER_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BAZERIES_CIPHER_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BAZERIES_CIPHER_D73_ERRORS_H */
