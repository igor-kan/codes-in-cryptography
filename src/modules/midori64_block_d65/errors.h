#ifndef MIDORI64_BLOCK_D65_ERRORS_H
#define MIDORI64_BLOCK_D65_ERRORS_H

typedef enum midori64_block_d65_err {
    MIDORI64_BLOCK_D65_OK = 0,
    MIDORI64_BLOCK_D65_ERR_NULL = -1,
    MIDORI64_BLOCK_D65_ERR_BOUNDS = -2,
    MIDORI64_BLOCK_D65_ERR_INVALID = -3,
    MIDORI64_BLOCK_D65_ERR_OVERFLOW = -4,
    MIDORI64_BLOCK_D65_ERR_INVARIANT = -5
} midori64_block_d65_err_t;



static inline const char* midori64_block_d65_err_str(midori64_block_d65_err_t err) {
    switch (err) {
        case MIDORI64_BLOCK_D65_OK: return "ok";
        case MIDORI64_BLOCK_D65_ERR_NULL: return "null pointer supplied";
        case MIDORI64_BLOCK_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case MIDORI64_BLOCK_D65_ERR_INVALID: return "domain precondition violated";
        case MIDORI64_BLOCK_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case MIDORI64_BLOCK_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* MIDORI64_BLOCK_D65_ERRORS_H */
