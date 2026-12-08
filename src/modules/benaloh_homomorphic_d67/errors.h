#ifndef BENALOH_HOMOMORPHIC_D67_ERRORS_H
#define BENALOH_HOMOMORPHIC_D67_ERRORS_H

typedef enum benaloh_homomorphic_d67_err {
    BENALOH_HOMOMORPHIC_D67_OK = 0,
    BENALOH_HOMOMORPHIC_D67_ERR_NULL = -1,
    BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS = -2,
    BENALOH_HOMOMORPHIC_D67_ERR_INVALID = -3,
    BENALOH_HOMOMORPHIC_D67_ERR_OVERFLOW = -4,
    BENALOH_HOMOMORPHIC_D67_ERR_INVARIANT = -5
} benaloh_homomorphic_d67_err_t;



static inline const char* benaloh_homomorphic_d67_err_str(benaloh_homomorphic_d67_err_t err) {
    switch (err) {
        case BENALOH_HOMOMORPHIC_D67_OK: return "ok";
        case BENALOH_HOMOMORPHIC_D67_ERR_NULL: return "null pointer supplied";
        case BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BENALOH_HOMOMORPHIC_D67_ERR_INVALID: return "domain precondition violated";
        case BENALOH_HOMOMORPHIC_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BENALOH_HOMOMORPHIC_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BENALOH_HOMOMORPHIC_D67_ERRORS_H */
