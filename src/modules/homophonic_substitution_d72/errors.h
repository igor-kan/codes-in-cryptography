#ifndef HOMOPHONIC_SUBSTITUTION_D72_ERRORS_H
#define HOMOPHONIC_SUBSTITUTION_D72_ERRORS_H

typedef enum homophonic_substitution_d72_err {
    HOMOPHONIC_SUBSTITUTION_D72_OK = 0,
    HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL = -1,
    HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS = -2,
    HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID = -3,
    HOMOPHONIC_SUBSTITUTION_D72_ERR_OVERFLOW = -4,
    HOMOPHONIC_SUBSTITUTION_D72_ERR_INVARIANT = -5
} homophonic_substitution_d72_err_t;



static inline const char* homophonic_substitution_d72_err_str(homophonic_substitution_d72_err_t err) {
    switch (err) {
        case HOMOPHONIC_SUBSTITUTION_D72_OK: return "ok";
        case HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL: return "null pointer supplied";
        case HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID: return "domain precondition violated";
        case HOMOPHONIC_SUBSTITUTION_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case HOMOPHONIC_SUBSTITUTION_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* HOMOPHONIC_SUBSTITUTION_D72_ERRORS_H */
