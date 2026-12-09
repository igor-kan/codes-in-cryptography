#ifndef FEISTEL_NETWORK_D68_ERRORS_H
#define FEISTEL_NETWORK_D68_ERRORS_H

typedef enum feistel_network_d68_err {
    FEISTEL_NETWORK_D68_OK = 0,
    FEISTEL_NETWORK_D68_ERR_NULL = -1,
    FEISTEL_NETWORK_D68_ERR_BOUNDS = -2,
    FEISTEL_NETWORK_D68_ERR_INVALID = -3,
    FEISTEL_NETWORK_D68_ERR_OVERFLOW = -4,
    FEISTEL_NETWORK_D68_ERR_INVARIANT = -5
} feistel_network_d68_err_t;



static inline const char* feistel_network_d68_err_str(feistel_network_d68_err_t err) {
    switch (err) {
        case FEISTEL_NETWORK_D68_OK: return "ok";
        case FEISTEL_NETWORK_D68_ERR_NULL: return "null pointer supplied";
        case FEISTEL_NETWORK_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case FEISTEL_NETWORK_D68_ERR_INVALID: return "domain precondition violated";
        case FEISTEL_NETWORK_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case FEISTEL_NETWORK_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* FEISTEL_NETWORK_D68_ERRORS_H */
