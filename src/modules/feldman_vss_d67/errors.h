#ifndef FELDMAN_VSS_D67_ERRORS_H
#define FELDMAN_VSS_D67_ERRORS_H

typedef enum feldman_vss_d67_err {
    FELDMAN_VSS_D67_OK = 0,
    FELDMAN_VSS_D67_ERR_NULL = -1,
    FELDMAN_VSS_D67_ERR_BOUNDS = -2,
    FELDMAN_VSS_D67_ERR_INVALID = -3,
    FELDMAN_VSS_D67_ERR_OVERFLOW = -4,
    FELDMAN_VSS_D67_ERR_INVARIANT = -5
} feldman_vss_d67_err_t;



static inline const char* feldman_vss_d67_err_str(feldman_vss_d67_err_t err) {
    switch (err) {
        case FELDMAN_VSS_D67_OK: return "ok";
        case FELDMAN_VSS_D67_ERR_NULL: return "null pointer supplied";
        case FELDMAN_VSS_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case FELDMAN_VSS_D67_ERR_INVALID: return "domain precondition violated";
        case FELDMAN_VSS_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case FELDMAN_VSS_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* FELDMAN_VSS_D67_ERRORS_H */
