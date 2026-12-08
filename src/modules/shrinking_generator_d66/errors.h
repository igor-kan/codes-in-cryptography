#ifndef SHRINKING_GENERATOR_D66_ERRORS_H
#define SHRINKING_GENERATOR_D66_ERRORS_H

typedef enum shrinking_generator_d66_err {
    SHRINKING_GENERATOR_D66_OK = 0,
    SHRINKING_GENERATOR_D66_ERR_NULL = -1,
    SHRINKING_GENERATOR_D66_ERR_BOUNDS = -2,
    SHRINKING_GENERATOR_D66_ERR_INVALID = -3,
    SHRINKING_GENERATOR_D66_ERR_OVERFLOW = -4,
    SHRINKING_GENERATOR_D66_ERR_INVARIANT = -5
} shrinking_generator_d66_err_t;



static inline const char* shrinking_generator_d66_err_str(shrinking_generator_d66_err_t err) {
    switch (err) {
        case SHRINKING_GENERATOR_D66_OK: return "ok";
        case SHRINKING_GENERATOR_D66_ERR_NULL: return "null pointer supplied";
        case SHRINKING_GENERATOR_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SHRINKING_GENERATOR_D66_ERR_INVALID: return "domain precondition violated";
        case SHRINKING_GENERATOR_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SHRINKING_GENERATOR_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SHRINKING_GENERATOR_D66_ERRORS_H */
