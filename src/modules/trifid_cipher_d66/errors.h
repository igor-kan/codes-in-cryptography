#ifndef TRIFID_CIPHER_D66_ERRORS_H
#define TRIFID_CIPHER_D66_ERRORS_H

typedef enum trifid_cipher_d66_err {
    TRIFID_CIPHER_D66_OK = 0,
    TRIFID_CIPHER_D66_ERR_NULL = -1,
    TRIFID_CIPHER_D66_ERR_BOUNDS = -2,
    TRIFID_CIPHER_D66_ERR_INVALID = -3,
    TRIFID_CIPHER_D66_ERR_OVERFLOW = -4,
    TRIFID_CIPHER_D66_ERR_INVARIANT = -5
} trifid_cipher_d66_err_t;



static inline const char* trifid_cipher_d66_err_str(trifid_cipher_d66_err_t err) {
    switch (err) {
        case TRIFID_CIPHER_D66_OK: return "ok";
        case TRIFID_CIPHER_D66_ERR_NULL: return "null pointer supplied";
        case TRIFID_CIPHER_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case TRIFID_CIPHER_D66_ERR_INVALID: return "domain precondition violated";
        case TRIFID_CIPHER_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case TRIFID_CIPHER_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* TRIFID_CIPHER_D66_ERRORS_H */
