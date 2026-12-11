#ifndef FIBONACCI_LFSR_D69_ERRORS_H
#define FIBONACCI_LFSR_D69_ERRORS_H

typedef enum fibonacci_lfsr_d69_err {
    FIBONACCI_LFSR_D69_OK = 0,
    FIBONACCI_LFSR_D69_ERR_NULL = -1,
    FIBONACCI_LFSR_D69_ERR_BOUNDS = -2,
    FIBONACCI_LFSR_D69_ERR_INVALID = -3,
    FIBONACCI_LFSR_D69_ERR_OVERFLOW = -4,
    FIBONACCI_LFSR_D69_ERR_INVARIANT = -5
} fibonacci_lfsr_d69_err_t;



static inline const char* fibonacci_lfsr_d69_err_str(fibonacci_lfsr_d69_err_t err) {
    switch (err) {
        case FIBONACCI_LFSR_D69_OK: return "ok";
        case FIBONACCI_LFSR_D69_ERR_NULL: return "null pointer supplied";
        case FIBONACCI_LFSR_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case FIBONACCI_LFSR_D69_ERR_INVALID: return "domain precondition violated";
        case FIBONACCI_LFSR_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case FIBONACCI_LFSR_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* FIBONACCI_LFSR_D69_ERRORS_H */
