#ifndef BIFID_PERIOD_D63_ERRORS_H
#define BIFID_PERIOD_D63_ERRORS_H

typedef enum bifid_period_d63_err {
    BIFID_PERIOD_D63_OK = 0,
    BIFID_PERIOD_D63_ERR_NULL = -1,
    BIFID_PERIOD_D63_ERR_BOUNDS = -2,
    BIFID_PERIOD_D63_ERR_INVALID = -3,
    BIFID_PERIOD_D63_ERR_OVERFLOW = -4,
    BIFID_PERIOD_D63_ERR_INVARIANT = -5
} bifid_period_d63_err_t;



static inline const char* bifid_period_d63_err_str(bifid_period_d63_err_t err) {
    switch (err) {
        case BIFID_PERIOD_D63_OK: return "ok";
        case BIFID_PERIOD_D63_ERR_NULL: return "null pointer supplied";
        case BIFID_PERIOD_D63_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BIFID_PERIOD_D63_ERR_INVALID: return "domain precondition violated";
        case BIFID_PERIOD_D63_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BIFID_PERIOD_D63_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BIFID_PERIOD_D63_ERRORS_H */
