#ifndef WINTERNITZ_OTS_D65_ERRORS_H
#define WINTERNITZ_OTS_D65_ERRORS_H

typedef enum winternitz_ots_d65_err {
    WINTERNITZ_OTS_D65_OK = 0,
    WINTERNITZ_OTS_D65_ERR_NULL = -1,
    WINTERNITZ_OTS_D65_ERR_BOUNDS = -2,
    WINTERNITZ_OTS_D65_ERR_INVALID = -3,
    WINTERNITZ_OTS_D65_ERR_OVERFLOW = -4,
    WINTERNITZ_OTS_D65_ERR_INVARIANT = -5
} winternitz_ots_d65_err_t;



static inline const char* winternitz_ots_d65_err_str(winternitz_ots_d65_err_t err) {
    switch (err) {
        case WINTERNITZ_OTS_D65_OK: return "ok";
        case WINTERNITZ_OTS_D65_ERR_NULL: return "null pointer supplied";
        case WINTERNITZ_OTS_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case WINTERNITZ_OTS_D65_ERR_INVALID: return "domain precondition violated";
        case WINTERNITZ_OTS_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case WINTERNITZ_OTS_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* WINTERNITZ_OTS_D65_ERRORS_H */
