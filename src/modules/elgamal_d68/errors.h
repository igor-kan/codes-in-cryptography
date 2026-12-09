#ifndef ELGAMAL_D68_ERRORS_H
#define ELGAMAL_D68_ERRORS_H

typedef enum elgamal_d68_err {
    ELGAMAL_D68_OK = 0,
    ELGAMAL_D68_ERR_NULL = -1,
    ELGAMAL_D68_ERR_BOUNDS = -2,
    ELGAMAL_D68_ERR_INVALID = -3,
    ELGAMAL_D68_ERR_OVERFLOW = -4,
    ELGAMAL_D68_ERR_INVARIANT = -5
} elgamal_d68_err_t;



static inline const char* elgamal_d68_err_str(elgamal_d68_err_t err) {
    switch (err) {
        case ELGAMAL_D68_OK: return "ok";
        case ELGAMAL_D68_ERR_NULL: return "null pointer supplied";
        case ELGAMAL_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ELGAMAL_D68_ERR_INVALID: return "domain precondition violated";
        case ELGAMAL_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ELGAMAL_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ELGAMAL_D68_ERRORS_H */
