#ifndef TWO_SQUARE_CIPHER_D72_ERRORS_H
#define TWO_SQUARE_CIPHER_D72_ERRORS_H

typedef enum two_square_cipher_d72_err {
    TWO_SQUARE_CIPHER_D72_OK = 0,
    TWO_SQUARE_CIPHER_D72_ERR_NULL = -1,
    TWO_SQUARE_CIPHER_D72_ERR_BOUNDS = -2,
    TWO_SQUARE_CIPHER_D72_ERR_INVALID = -3,
    TWO_SQUARE_CIPHER_D72_ERR_OVERFLOW = -4,
    TWO_SQUARE_CIPHER_D72_ERR_INVARIANT = -5
} two_square_cipher_d72_err_t;



static inline const char* two_square_cipher_d72_err_str(two_square_cipher_d72_err_t err) {
    switch (err) {
        case TWO_SQUARE_CIPHER_D72_OK: return "ok";
        case TWO_SQUARE_CIPHER_D72_ERR_NULL: return "null pointer supplied";
        case TWO_SQUARE_CIPHER_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case TWO_SQUARE_CIPHER_D72_ERR_INVALID: return "domain precondition violated";
        case TWO_SQUARE_CIPHER_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case TWO_SQUARE_CIPHER_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* TWO_SQUARE_CIPHER_D72_ERRORS_H */
