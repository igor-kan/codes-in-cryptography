#ifndef RECTANGLE_BLOCK_D65_ERRORS_H
#define RECTANGLE_BLOCK_D65_ERRORS_H

typedef enum rectangle_block_d65_err {
    RECTANGLE_BLOCK_D65_OK = 0,
    RECTANGLE_BLOCK_D65_ERR_NULL = -1,
    RECTANGLE_BLOCK_D65_ERR_BOUNDS = -2,
    RECTANGLE_BLOCK_D65_ERR_INVALID = -3,
    RECTANGLE_BLOCK_D65_ERR_OVERFLOW = -4,
    RECTANGLE_BLOCK_D65_ERR_INVARIANT = -5
} rectangle_block_d65_err_t;



static inline const char* rectangle_block_d65_err_str(rectangle_block_d65_err_t err) {
    switch (err) {
        case RECTANGLE_BLOCK_D65_OK: return "ok";
        case RECTANGLE_BLOCK_D65_ERR_NULL: return "null pointer supplied";
        case RECTANGLE_BLOCK_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case RECTANGLE_BLOCK_D65_ERR_INVALID: return "domain precondition violated";
        case RECTANGLE_BLOCK_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case RECTANGLE_BLOCK_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* RECTANGLE_BLOCK_D65_ERRORS_H */
