#ifndef COLUMNAR_TRANSPOSITION_D69_ERRORS_H
#define COLUMNAR_TRANSPOSITION_D69_ERRORS_H

typedef enum columnar_transposition_d69_err {
    COLUMNAR_TRANSPOSITION_D69_OK = 0,
    COLUMNAR_TRANSPOSITION_D69_ERR_NULL = -1,
    COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS = -2,
    COLUMNAR_TRANSPOSITION_D69_ERR_INVALID = -3,
    COLUMNAR_TRANSPOSITION_D69_ERR_OVERFLOW = -4,
    COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT = -5
} columnar_transposition_d69_err_t;



static inline const char* columnar_transposition_d69_err_str(columnar_transposition_d69_err_t err) {
    switch (err) {
        case COLUMNAR_TRANSPOSITION_D69_OK: return "ok";
        case COLUMNAR_TRANSPOSITION_D69_ERR_NULL: return "null pointer supplied";
        case COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case COLUMNAR_TRANSPOSITION_D69_ERR_INVALID: return "domain precondition violated";
        case COLUMNAR_TRANSPOSITION_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* COLUMNAR_TRANSPOSITION_D69_ERRORS_H */
