#ifndef MYSZKOWSKI_TRANSPOSITION_D72_ERRORS_H
#define MYSZKOWSKI_TRANSPOSITION_D72_ERRORS_H

typedef enum myszkowski_transposition_d72_err {
    MYSZKOWSKI_TRANSPOSITION_D72_OK = 0,
    MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL = -1,
    MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS = -2,
    MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID = -3,
    MYSZKOWSKI_TRANSPOSITION_D72_ERR_OVERFLOW = -4,
    MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT = -5
} myszkowski_transposition_d72_err_t;



static inline const char* myszkowski_transposition_d72_err_str(myszkowski_transposition_d72_err_t err) {
    switch (err) {
        case MYSZKOWSKI_TRANSPOSITION_D72_OK: return "ok";
        case MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL: return "null pointer supplied";
        case MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID: return "domain precondition violated";
        case MYSZKOWSKI_TRANSPOSITION_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* MYSZKOWSKI_TRANSPOSITION_D72_ERRORS_H */
