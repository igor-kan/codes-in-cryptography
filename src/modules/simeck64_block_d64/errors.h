#ifndef SIMECK64_BLOCK_D64_ERRORS_H
#define SIMECK64_BLOCK_D64_ERRORS_H

typedef enum simeck64_block_d64_err {
    SIMECK64_BLOCK_D64_OK = 0,
    SIMECK64_BLOCK_D64_ERR_NULL = -1,
    SIMECK64_BLOCK_D64_ERR_BOUNDS = -2,
    SIMECK64_BLOCK_D64_ERR_INVALID = -3,
    SIMECK64_BLOCK_D64_ERR_OVERFLOW = -4,
    SIMECK64_BLOCK_D64_ERR_INVARIANT = -5
} simeck64_block_d64_err_t;



static inline const char* simeck64_block_d64_err_str(simeck64_block_d64_err_t err) {
    switch (err) {
        case SIMECK64_BLOCK_D64_OK: return "ok";
        case SIMECK64_BLOCK_D64_ERR_NULL: return "null pointer supplied";
        case SIMECK64_BLOCK_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SIMECK64_BLOCK_D64_ERR_INVALID: return "domain precondition violated";
        case SIMECK64_BLOCK_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SIMECK64_BLOCK_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SIMECK64_BLOCK_D64_ERRORS_H */
