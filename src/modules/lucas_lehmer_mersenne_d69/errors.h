#ifndef LUCAS_LEHMER_MERSENNE_D69_ERRORS_H
#define LUCAS_LEHMER_MERSENNE_D69_ERRORS_H

typedef enum lucas_lehmer_mersenne_d69_err {
    LUCAS_LEHMER_MERSENNE_D69_OK = 0,
    LUCAS_LEHMER_MERSENNE_D69_ERR_NULL = -1,
    LUCAS_LEHMER_MERSENNE_D69_ERR_BOUNDS = -2,
    LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID = -3,
    LUCAS_LEHMER_MERSENNE_D69_ERR_OVERFLOW = -4,
    LUCAS_LEHMER_MERSENNE_D69_ERR_INVARIANT = -5
} lucas_lehmer_mersenne_d69_err_t;



static inline const char* lucas_lehmer_mersenne_d69_err_str(lucas_lehmer_mersenne_d69_err_t err) {
    switch (err) {
        case LUCAS_LEHMER_MERSENNE_D69_OK: return "ok";
        case LUCAS_LEHMER_MERSENNE_D69_ERR_NULL: return "null pointer supplied";
        case LUCAS_LEHMER_MERSENNE_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID: return "domain precondition violated";
        case LUCAS_LEHMER_MERSENNE_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case LUCAS_LEHMER_MERSENNE_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* LUCAS_LEHMER_MERSENNE_D69_ERRORS_H */
