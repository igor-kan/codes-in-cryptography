#ifndef SM4_BLOCK_D65_ERRORS_H
#define SM4_BLOCK_D65_ERRORS_H

typedef enum sm4_block_d65_err {
    SM4_BLOCK_D65_OK = 0,
    SM4_BLOCK_D65_ERR_NULL = -1,
    SM4_BLOCK_D65_ERR_BOUNDS = -2,
    SM4_BLOCK_D65_ERR_INVALID = -3,
    SM4_BLOCK_D65_ERR_OVERFLOW = -4,
    SM4_BLOCK_D65_ERR_INVARIANT = -5
} sm4_block_d65_err_t;



static inline const char* sm4_block_d65_err_str(sm4_block_d65_err_t err) {
    switch (err) {
        case SM4_BLOCK_D65_OK: return "ok";
        case SM4_BLOCK_D65_ERR_NULL: return "null pointer supplied";
        case SM4_BLOCK_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SM4_BLOCK_D65_ERR_INVALID: return "domain precondition violated";
        case SM4_BLOCK_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SM4_BLOCK_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SM4_BLOCK_D65_ERRORS_H */
