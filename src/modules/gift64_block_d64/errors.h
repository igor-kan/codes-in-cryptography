#ifndef GIFT64_BLOCK_D64_ERRORS_H
#define GIFT64_BLOCK_D64_ERRORS_H

typedef enum gift64_block_d64_err {
    GIFT64_BLOCK_D64_OK = 0,
    GIFT64_BLOCK_D64_ERR_NULL = -1,
    GIFT64_BLOCK_D64_ERR_BOUNDS = -2,
    GIFT64_BLOCK_D64_ERR_INVALID = -3,
    GIFT64_BLOCK_D64_ERR_OVERFLOW = -4,
    GIFT64_BLOCK_D64_ERR_INVARIANT = -5
} gift64_block_d64_err_t;



static inline const char* gift64_block_d64_err_str(gift64_block_d64_err_t err) {
    switch (err) {
        case GIFT64_BLOCK_D64_OK: return "ok";
        case GIFT64_BLOCK_D64_ERR_NULL: return "null pointer supplied";
        case GIFT64_BLOCK_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GIFT64_BLOCK_D64_ERR_INVALID: return "domain precondition violated";
        case GIFT64_BLOCK_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GIFT64_BLOCK_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GIFT64_BLOCK_D64_ERRORS_H */
