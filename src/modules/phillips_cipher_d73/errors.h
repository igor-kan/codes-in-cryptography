#ifndef PHILLIPS_CIPHER_D73_ERRORS_H
#define PHILLIPS_CIPHER_D73_ERRORS_H

typedef enum phillips_cipher_d73_err {
    PHILLIPS_CIPHER_D73_OK = 0,
    PHILLIPS_CIPHER_D73_ERR_NULL = -1,
    PHILLIPS_CIPHER_D73_ERR_BOUNDS = -2,
    PHILLIPS_CIPHER_D73_ERR_INVALID = -3,
    PHILLIPS_CIPHER_D73_ERR_OVERFLOW = -4,
    PHILLIPS_CIPHER_D73_ERR_INVARIANT = -5
} phillips_cipher_d73_err_t;



static inline const char* phillips_cipher_d73_err_str(phillips_cipher_d73_err_t err) {
    switch (err) {
        case PHILLIPS_CIPHER_D73_OK: return "ok";
        case PHILLIPS_CIPHER_D73_ERR_NULL: return "null pointer supplied";
        case PHILLIPS_CIPHER_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case PHILLIPS_CIPHER_D73_ERR_INVALID: return "domain precondition violated";
        case PHILLIPS_CIPHER_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case PHILLIPS_CIPHER_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* PHILLIPS_CIPHER_D73_ERRORS_H */
