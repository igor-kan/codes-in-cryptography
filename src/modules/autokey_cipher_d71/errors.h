#ifndef AUTOKEY_CIPHER_D71_ERRORS_H
#define AUTOKEY_CIPHER_D71_ERRORS_H

typedef enum autokey_cipher_d71_err {
    AUTOKEY_CIPHER_D71_OK = 0,
    AUTOKEY_CIPHER_D71_ERR_NULL = -1,
    AUTOKEY_CIPHER_D71_ERR_BOUNDS = -2,
    AUTOKEY_CIPHER_D71_ERR_INVALID = -3,
    AUTOKEY_CIPHER_D71_ERR_OVERFLOW = -4,
    AUTOKEY_CIPHER_D71_ERR_INVARIANT = -5
} autokey_cipher_d71_err_t;



static inline const char* autokey_cipher_d71_err_str(autokey_cipher_d71_err_t err) {
    switch (err) {
        case AUTOKEY_CIPHER_D71_OK: return "ok";
        case AUTOKEY_CIPHER_D71_ERR_NULL: return "null pointer supplied";
        case AUTOKEY_CIPHER_D71_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case AUTOKEY_CIPHER_D71_ERR_INVALID: return "domain precondition violated";
        case AUTOKEY_CIPHER_D71_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case AUTOKEY_CIPHER_D71_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* AUTOKEY_CIPHER_D71_ERRORS_H */
