#ifndef BLIND_SIGNATURE_D67_ERRORS_H
#define BLIND_SIGNATURE_D67_ERRORS_H

typedef enum blind_signature_d67_err {
    BLIND_SIGNATURE_D67_OK = 0,
    BLIND_SIGNATURE_D67_ERR_NULL = -1,
    BLIND_SIGNATURE_D67_ERR_BOUNDS = -2,
    BLIND_SIGNATURE_D67_ERR_INVALID = -3,
    BLIND_SIGNATURE_D67_ERR_OVERFLOW = -4,
    BLIND_SIGNATURE_D67_ERR_INVARIANT = -5
} blind_signature_d67_err_t;



static inline const char* blind_signature_d67_err_str(blind_signature_d67_err_t err) {
    switch (err) {
        case BLIND_SIGNATURE_D67_OK: return "ok";
        case BLIND_SIGNATURE_D67_ERR_NULL: return "null pointer supplied";
        case BLIND_SIGNATURE_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BLIND_SIGNATURE_D67_ERR_INVALID: return "domain precondition violated";
        case BLIND_SIGNATURE_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BLIND_SIGNATURE_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BLIND_SIGNATURE_D67_ERRORS_H */
