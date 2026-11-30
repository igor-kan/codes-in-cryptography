#ifndef ISAAC_CSPRNG_D63_ERRORS_H
#define ISAAC_CSPRNG_D63_ERRORS_H

typedef enum isaac_csprng_d63_err {
    ISAAC_CSPRNG_D63_OK = 0,
    ISAAC_CSPRNG_D63_ERR_NULL = -1,
    ISAAC_CSPRNG_D63_ERR_BOUNDS = -2,
    ISAAC_CSPRNG_D63_ERR_INVALID = -3,
    ISAAC_CSPRNG_D63_ERR_OVERFLOW = -4,
    ISAAC_CSPRNG_D63_ERR_INVARIANT = -5
} isaac_csprng_d63_err_t;



static inline const char* isaac_csprng_d63_err_str(isaac_csprng_d63_err_t err) {
    switch (err) {
        case ISAAC_CSPRNG_D63_OK: return "ok";
        case ISAAC_CSPRNG_D63_ERR_NULL: return "null pointer supplied";
        case ISAAC_CSPRNG_D63_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ISAAC_CSPRNG_D63_ERR_INVALID: return "domain precondition violated";
        case ISAAC_CSPRNG_D63_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ISAAC_CSPRNG_D63_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ISAAC_CSPRNG_D63_ERRORS_H */
