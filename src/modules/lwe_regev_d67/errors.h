#ifndef LWE_REGEV_D67_ERRORS_H
#define LWE_REGEV_D67_ERRORS_H

typedef enum lwe_regev_d67_err {
    LWE_REGEV_D67_OK = 0,
    LWE_REGEV_D67_ERR_NULL = -1,
    LWE_REGEV_D67_ERR_BOUNDS = -2,
    LWE_REGEV_D67_ERR_INVALID = -3,
    LWE_REGEV_D67_ERR_OVERFLOW = -4,
    LWE_REGEV_D67_ERR_INVARIANT = -5
} lwe_regev_d67_err_t;



static inline const char* lwe_regev_d67_err_str(lwe_regev_d67_err_t err) {
    switch (err) {
        case LWE_REGEV_D67_OK: return "ok";
        case LWE_REGEV_D67_ERR_NULL: return "null pointer supplied";
        case LWE_REGEV_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case LWE_REGEV_D67_ERR_INVALID: return "domain precondition violated";
        case LWE_REGEV_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case LWE_REGEV_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* LWE_REGEV_D67_ERRORS_H */
