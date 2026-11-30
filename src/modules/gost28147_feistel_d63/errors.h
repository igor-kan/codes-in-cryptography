#ifndef GOST28147_FEISTEL_D63_ERRORS_H
#define GOST28147_FEISTEL_D63_ERRORS_H

typedef enum gost28147_feistel_d63_err {
    GOST28147_FEISTEL_D63_OK = 0,
    GOST28147_FEISTEL_D63_ERR_NULL = -1,
    GOST28147_FEISTEL_D63_ERR_BOUNDS = -2,
    GOST28147_FEISTEL_D63_ERR_INVALID = -3,
    GOST28147_FEISTEL_D63_ERR_OVERFLOW = -4,
    GOST28147_FEISTEL_D63_ERR_INVARIANT = -5
} gost28147_feistel_d63_err_t;



static inline const char* gost28147_feistel_d63_err_str(gost28147_feistel_d63_err_t err) {
    switch (err) {
        case GOST28147_FEISTEL_D63_OK: return "ok";
        case GOST28147_FEISTEL_D63_ERR_NULL: return "null pointer supplied";
        case GOST28147_FEISTEL_D63_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GOST28147_FEISTEL_D63_ERR_INVALID: return "domain precondition violated";
        case GOST28147_FEISTEL_D63_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GOST28147_FEISTEL_D63_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GOST28147_FEISTEL_D63_ERRORS_H */
