#ifndef EC_FP_ADD_D1224_ERRORS_H
#define EC_FP_ADD_D1224_ERRORS_H

typedef enum ec_fp_add_d1224_err {
    EC_FP_ADD_D1224_OK = 0,
    EC_FP_ADD_D1224_ERR_NULL = -1,
    EC_FP_ADD_D1224_ERR_BOUNDS = -2,
    EC_FP_ADD_D1224_ERR_INVALID = -3,
    EC_FP_ADD_D1224_ERR_OVERFLOW = -4,
    EC_FP_ADD_D1224_ERR_INVARIANT = -5
} ec_fp_add_d1224_err_t;



static inline const char* ec_fp_add_d1224_err_str(ec_fp_add_d1224_err_t err) {
    switch (err) {
        case EC_FP_ADD_D1224_OK: return "ok";
        case EC_FP_ADD_D1224_ERR_NULL: return "null pointer supplied";
        case EC_FP_ADD_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case EC_FP_ADD_D1224_ERR_INVALID: return "domain precondition violated";
        case EC_FP_ADD_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case EC_FP_ADD_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* EC_FP_ADD_D1224_ERRORS_H */
