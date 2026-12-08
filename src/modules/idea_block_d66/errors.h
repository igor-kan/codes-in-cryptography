#ifndef IDEA_BLOCK_D66_ERRORS_H
#define IDEA_BLOCK_D66_ERRORS_H

typedef enum idea_block_d66_err {
    IDEA_BLOCK_D66_OK = 0,
    IDEA_BLOCK_D66_ERR_NULL = -1,
    IDEA_BLOCK_D66_ERR_BOUNDS = -2,
    IDEA_BLOCK_D66_ERR_INVALID = -3,
    IDEA_BLOCK_D66_ERR_OVERFLOW = -4,
    IDEA_BLOCK_D66_ERR_INVARIANT = -5
} idea_block_d66_err_t;



static inline const char* idea_block_d66_err_str(idea_block_d66_err_t err) {
    switch (err) {
        case IDEA_BLOCK_D66_OK: return "ok";
        case IDEA_BLOCK_D66_ERR_NULL: return "null pointer supplied";
        case IDEA_BLOCK_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case IDEA_BLOCK_D66_ERR_INVALID: return "domain precondition violated";
        case IDEA_BLOCK_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case IDEA_BLOCK_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* IDEA_BLOCK_D66_ERRORS_H */
