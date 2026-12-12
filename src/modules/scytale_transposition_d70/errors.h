#ifndef SCYTALE_TRANSPOSITION_D70_ERRORS_H
#define SCYTALE_TRANSPOSITION_D70_ERRORS_H

typedef enum scytale_transposition_d70_err {
    SCYTALE_TRANSPOSITION_D70_OK = 0,
    SCYTALE_TRANSPOSITION_D70_ERR_NULL = -1,
    SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS = -2,
    SCYTALE_TRANSPOSITION_D70_ERR_INVALID = -3,
    SCYTALE_TRANSPOSITION_D70_ERR_OVERFLOW = -4,
    SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT = -5
} scytale_transposition_d70_err_t;



static inline const char* scytale_transposition_d70_err_str(scytale_transposition_d70_err_t err) {
    switch (err) {
        case SCYTALE_TRANSPOSITION_D70_OK: return "ok";
        case SCYTALE_TRANSPOSITION_D70_ERR_NULL: return "null pointer supplied";
        case SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SCYTALE_TRANSPOSITION_D70_ERR_INVALID: return "domain precondition violated";
        case SCYTALE_TRANSPOSITION_D70_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SCYTALE_TRANSPOSITION_D70_ERRORS_H */
