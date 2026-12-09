#ifndef VIGENERE_D68_ERRORS_H
#define VIGENERE_D68_ERRORS_H

typedef enum vigenere_d68_err {
    VIGENERE_D68_OK = 0,
    VIGENERE_D68_ERR_NULL = -1,
    VIGENERE_D68_ERR_BOUNDS = -2,
    VIGENERE_D68_ERR_INVALID = -3,
    VIGENERE_D68_ERR_OVERFLOW = -4,
    VIGENERE_D68_ERR_INVARIANT = -5
} vigenere_d68_err_t;



static inline const char* vigenere_d68_err_str(vigenere_d68_err_t err) {
    switch (err) {
        case VIGENERE_D68_OK: return "ok";
        case VIGENERE_D68_ERR_NULL: return "null pointer supplied";
        case VIGENERE_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case VIGENERE_D68_ERR_INVALID: return "domain precondition violated";
        case VIGENERE_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case VIGENERE_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* VIGENERE_D68_ERRORS_H */
