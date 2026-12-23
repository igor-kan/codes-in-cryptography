#ifndef SHAMIR_GF257_D1223_ERRORS_H
#define SHAMIR_GF257_D1223_ERRORS_H

typedef enum shamir_gf257_d1223_err {
    SHAMIR_GF257_D1223_OK = 0,
    SHAMIR_GF257_D1223_ERR_NULL = -1,
    SHAMIR_GF257_D1223_ERR_BOUNDS = -2,
    SHAMIR_GF257_D1223_ERR_INVALID = -3,
    SHAMIR_GF257_D1223_ERR_OVERFLOW = -4,
    SHAMIR_GF257_D1223_ERR_INVARIANT = -5
} shamir_gf257_d1223_err_t;



static inline const char* shamir_gf257_d1223_err_str(shamir_gf257_d1223_err_t err) {
    switch (err) {
        case SHAMIR_GF257_D1223_OK: return "ok";
        case SHAMIR_GF257_D1223_ERR_NULL: return "null pointer supplied";
        case SHAMIR_GF257_D1223_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SHAMIR_GF257_D1223_ERR_INVALID: return "domain precondition violated";
        case SHAMIR_GF257_D1223_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SHAMIR_GF257_D1223_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SHAMIR_GF257_D1223_ERRORS_H */
