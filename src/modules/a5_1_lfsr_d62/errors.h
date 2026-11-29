#ifndef A5_1_LFSR_D62_ERRORS_H
#define A5_1_LFSR_D62_ERRORS_H

typedef enum a5_1_lfsr_d62_err {
    A5_1_LFSR_D62_OK = 0,
    A5_1_LFSR_D62_ERR_NULL = -1,
    A5_1_LFSR_D62_ERR_BOUNDS = -2,
    A5_1_LFSR_D62_ERR_INVALID = -3,
    A5_1_LFSR_D62_ERR_OVERFLOW = -4,
    A5_1_LFSR_D62_ERR_INVARIANT = -5
} a5_1_lfsr_d62_err_t;



static inline const char* a5_1_lfsr_d62_err_str(a5_1_lfsr_d62_err_t err) {
    switch (err) {
        case A5_1_LFSR_D62_OK: return "ok";
        case A5_1_LFSR_D62_ERR_NULL: return "null pointer supplied";
        case A5_1_LFSR_D62_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case A5_1_LFSR_D62_ERR_INVALID: return "domain precondition violated";
        case A5_1_LFSR_D62_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case A5_1_LFSR_D62_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* A5_1_LFSR_D62_ERRORS_H */
