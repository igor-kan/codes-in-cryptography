#ifndef PORTA_CIPHER_D69_ERRORS_H
#define PORTA_CIPHER_D69_ERRORS_H

typedef enum porta_cipher_d69_err {
    PORTA_CIPHER_D69_OK = 0,
    PORTA_CIPHER_D69_ERR_NULL = -1,
    PORTA_CIPHER_D69_ERR_BOUNDS = -2,
    PORTA_CIPHER_D69_ERR_INVALID = -3,
    PORTA_CIPHER_D69_ERR_OVERFLOW = -4,
    PORTA_CIPHER_D69_ERR_INVARIANT = -5
} porta_cipher_d69_err_t;



static inline const char* porta_cipher_d69_err_str(porta_cipher_d69_err_t err) {
    switch (err) {
        case PORTA_CIPHER_D69_OK: return "ok";
        case PORTA_CIPHER_D69_ERR_NULL: return "null pointer supplied";
        case PORTA_CIPHER_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case PORTA_CIPHER_D69_ERR_INVALID: return "domain precondition violated";
        case PORTA_CIPHER_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case PORTA_CIPHER_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* PORTA_CIPHER_D69_ERRORS_H */
