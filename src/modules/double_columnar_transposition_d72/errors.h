#ifndef DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERRORS_H
#define DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERRORS_H

typedef enum double_columnar_transposition_d72_err {
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK = 0,
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL = -1,
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS = -2,
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID = -3,
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_OVERFLOW = -4,
    DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVARIANT = -5
} double_columnar_transposition_d72_err_t;



static inline const char* double_columnar_transposition_d72_err_str(double_columnar_transposition_d72_err_t err) {
    switch (err) {
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK: return "ok";
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL: return "null pointer supplied";
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID: return "domain precondition violated";
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERRORS_H */
