#ifndef CHAUM_PEDERSEN_D67_ERRORS_H
#define CHAUM_PEDERSEN_D67_ERRORS_H

typedef enum chaum_pedersen_d67_err {
    CHAUM_PEDERSEN_D67_OK = 0,
    CHAUM_PEDERSEN_D67_ERR_NULL = -1,
    CHAUM_PEDERSEN_D67_ERR_BOUNDS = -2,
    CHAUM_PEDERSEN_D67_ERR_INVALID = -3,
    CHAUM_PEDERSEN_D67_ERR_OVERFLOW = -4,
    CHAUM_PEDERSEN_D67_ERR_INVARIANT = -5
} chaum_pedersen_d67_err_t;



static inline const char* chaum_pedersen_d67_err_str(chaum_pedersen_d67_err_t err) {
    switch (err) {
        case CHAUM_PEDERSEN_D67_OK: return "ok";
        case CHAUM_PEDERSEN_D67_ERR_NULL: return "null pointer supplied";
        case CHAUM_PEDERSEN_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case CHAUM_PEDERSEN_D67_ERR_INVALID: return "domain precondition violated";
        case CHAUM_PEDERSEN_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case CHAUM_PEDERSEN_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* CHAUM_PEDERSEN_D67_ERRORS_H */
