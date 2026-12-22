#ifndef AMSCO_TRANSPOSITION_D72_ERRORS_H
#define AMSCO_TRANSPOSITION_D72_ERRORS_H

typedef enum amsco_transposition_d72_err {
    AMSCO_TRANSPOSITION_D72_OK = 0,
    AMSCO_TRANSPOSITION_D72_ERR_NULL = -1,
    AMSCO_TRANSPOSITION_D72_ERR_BOUNDS = -2,
    AMSCO_TRANSPOSITION_D72_ERR_INVALID = -3,
    AMSCO_TRANSPOSITION_D72_ERR_OVERFLOW = -4,
    AMSCO_TRANSPOSITION_D72_ERR_INVARIANT = -5
} amsco_transposition_d72_err_t;



static inline const char* amsco_transposition_d72_err_str(amsco_transposition_d72_err_t err) {
    switch (err) {
        case AMSCO_TRANSPOSITION_D72_OK: return "ok";
        case AMSCO_TRANSPOSITION_D72_ERR_NULL: return "null pointer supplied";
        case AMSCO_TRANSPOSITION_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case AMSCO_TRANSPOSITION_D72_ERR_INVALID: return "domain precondition violated";
        case AMSCO_TRANSPOSITION_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case AMSCO_TRANSPOSITION_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* AMSCO_TRANSPOSITION_D72_ERRORS_H */
