#ifndef GRONFELD_CIPHER_D70_ERRORS_H
#define GRONFELD_CIPHER_D70_ERRORS_H

typedef enum gronfeld_cipher_d70_err {
    GRONFELD_CIPHER_D70_OK = 0,
    GRONFELD_CIPHER_D70_ERR_NULL = -1,
    GRONFELD_CIPHER_D70_ERR_BOUNDS = -2,
    GRONFELD_CIPHER_D70_ERR_INVALID = -3,
    GRONFELD_CIPHER_D70_ERR_OVERFLOW = -4,
    GRONFELD_CIPHER_D70_ERR_INVARIANT = -5
} gronfeld_cipher_d70_err_t;



static inline const char* gronfeld_cipher_d70_err_str(gronfeld_cipher_d70_err_t err) {
    switch (err) {
        case GRONFELD_CIPHER_D70_OK: return "ok";
        case GRONFELD_CIPHER_D70_ERR_NULL: return "null pointer supplied";
        case GRONFELD_CIPHER_D70_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GRONFELD_CIPHER_D70_ERR_INVALID: return "domain precondition violated";
        case GRONFELD_CIPHER_D70_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GRONFELD_CIPHER_D70_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GRONFELD_CIPHER_D70_ERRORS_H */
