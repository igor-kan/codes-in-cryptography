#ifndef RAIL_FENCE_D68_ERRORS_H
#define RAIL_FENCE_D68_ERRORS_H

typedef enum rail_fence_d68_err {
    RAIL_FENCE_D68_OK = 0,
    RAIL_FENCE_D68_ERR_NULL = -1,
    RAIL_FENCE_D68_ERR_BOUNDS = -2,
    RAIL_FENCE_D68_ERR_INVALID = -3,
    RAIL_FENCE_D68_ERR_OVERFLOW = -4,
    RAIL_FENCE_D68_ERR_INVARIANT = -5
} rail_fence_d68_err_t;



static inline const char* rail_fence_d68_err_str(rail_fence_d68_err_t err) {
    switch (err) {
        case RAIL_FENCE_D68_OK: return "ok";
        case RAIL_FENCE_D68_ERR_NULL: return "null pointer supplied";
        case RAIL_FENCE_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case RAIL_FENCE_D68_ERR_INVALID: return "domain precondition violated";
        case RAIL_FENCE_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case RAIL_FENCE_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* RAIL_FENCE_D68_ERRORS_H */
