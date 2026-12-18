#ifndef TRITHEMIUS_CIPHER_D71_ERRORS_H
#define TRITHEMIUS_CIPHER_D71_ERRORS_H

typedef enum trithemius_cipher_d71_err {
    TRITHEMIUS_CIPHER_D71_OK = 0,
    TRITHEMIUS_CIPHER_D71_ERR_NULL = -1,
    TRITHEMIUS_CIPHER_D71_ERR_BOUNDS = -2,
    TRITHEMIUS_CIPHER_D71_ERR_INVALID = -3,
    TRITHEMIUS_CIPHER_D71_ERR_OVERFLOW = -4,
    TRITHEMIUS_CIPHER_D71_ERR_INVARIANT = -5
} trithemius_cipher_d71_err_t;



static inline const char* trithemius_cipher_d71_err_str(trithemius_cipher_d71_err_t err) {
    switch (err) {
        case TRITHEMIUS_CIPHER_D71_OK: return "ok";
        case TRITHEMIUS_CIPHER_D71_ERR_NULL: return "null pointer supplied";
        case TRITHEMIUS_CIPHER_D71_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case TRITHEMIUS_CIPHER_D71_ERR_INVALID: return "domain precondition violated";
        case TRITHEMIUS_CIPHER_D71_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case TRITHEMIUS_CIPHER_D71_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* TRITHEMIUS_CIPHER_D71_ERRORS_H */
